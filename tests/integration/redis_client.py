import asyncio


class RedisClient:
    def __init__(
        self,
        reader: asyncio.StreamReader,
        writer: asyncio.StreamWriter,
    ):
        self._reader = reader
        self._writer = writer

        self._received_data = bytearray()
        self._verified_data_length = 0

        self._condition = asyncio.Condition()
        self._send_lock = asyncio.Lock()

        self._monitor_error: Exception | None = None
        self._client_error: Exception | None = None
        self._remote_disconnected = False
        self._disconnecting = False

        self._monitor_task = asyncio.create_task(self._monitor_incoming_data())

    @classmethod
    async def connect(
        cls,
        host: str,
        port: int,
    ) -> "RedisClient":
        """Connect to the Redis server and start monitoring incoming data."""
        assert host is not None and port is not None
        reader, writer = await asyncio.open_connection(host, port)
        return cls(reader, writer)

    async def send(
        self,
        data: bytes,
        expected_response: bytes,
        timeout: float = 2.0,
    ) -> None:
        """Send raw data and verify the exact expected response."""
        if not data:
            raise ValueError("Data cannot be empty")

        if not expected_response:
            raise ValueError("Expected response cannot be empty")

        async with self._send_lock:
            self._raise_if_failed()
            self._verify_buffer_is_empty()

            self._writer.write(data)
            await self._writer.drain()

            await self._wait_for_response(expected_response, timeout)

    async def verify_no_data_left(self) -> None:
        """Verify that no unverified data remains in the receive buffer."""
        async with self._condition:
            self._raise_if_failed()

            if self._has_unverified_data():
                raise AssertionError(
                    "Unexpected data remaining in receive buffer: "
                    f"{self._get_unverified_data()!r}"
                )

    async def disconnect(self) -> None:
        """Disconnect from the server and stop the background monitor."""
        if self._disconnecting:
            return

        self._disconnecting = True

        self._writer.close()
        await self._writer.wait_closed()

        await self._monitor_task

    async def _monitor_incoming_data(self) -> None:
        while True:
            try:
                data = await self._reader.read(4096)

                async with self._condition:
                    if not data:
                        if not self._disconnecting:
                            self._remote_disconnected = True

                        self._condition.notify_all()
                        return

                    self._received_data.extend(data)
                    self._condition.notify_all()

            except asyncio.CancelledError:
                raise
            except Exception as error:
                async with self._condition:
                    self._monitor_error = error
                    self._condition.notify_all()
                return

    async def _wait_for_response(
        self,
        expected_response: bytes,
        timeout: float,
    ) -> None:
        try:
            async with self._condition:
                expected_data_length = self._verified_data_length + len(
                    expected_response
                )

                await asyncio.wait_for(
                    self._condition.wait_for(
                        lambda: (
                            len(self._received_data) >= expected_data_length
                            or self._monitor_error is not None
                            or self._remote_disconnected
                        ),
                    ),
                    timeout=timeout,
                )

                self._raise_if_failed()

                actual_response = bytes(
                    self._received_data[
                        self._verified_data_length : expected_data_length
                    ]
                )

                self._verify_response(
                    actual_response,
                    expected_response,
                )

                self._verified_data_length = expected_data_length

                self._verify_buffer_is_empty()

        except TimeoutError:
            error = AssertionError(
                f"Timeout waiting for response: {expected_response!r}"
            )
            self._client_error = error
            raise error from None

        except AssertionError as error:
            self._client_error = error
            raise

    def _verify_response(
        self,
        actual_response: bytes,
        expected_response: bytes,
    ) -> None:
        if actual_response != expected_response:
            raise AssertionError(
                f"Unexpected response:\n"
                f"Expected: {expected_response!r}\n"
                f"Received: {actual_response!r}"
            )

    def _verify_buffer_is_empty(self) -> None:
        self._raise_if_failed()

        if self._has_unverified_data():
            error = AssertionError(
                "Unexpected data in receive buffer: " f"{self._get_unverified_data()!r}"
            )
            self._client_error = error
            raise error

    def _has_unverified_data(self) -> bool:
        return len(self._received_data) > self._verified_data_length

    def _get_unverified_data(self) -> bytes:
        return bytes(self._received_data[self._verified_data_length :])

    def _raise_if_failed(self) -> None:
        if self._client_error is not None:
            raise self._client_error

        if self._monitor_error is not None:
            raise ConnectionError("Error while receiving data") from self._monitor_error

        if self._remote_disconnected:
            raise ConnectionError("Server disconnected unexpectedly")
