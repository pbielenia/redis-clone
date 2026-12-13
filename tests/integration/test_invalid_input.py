import pytest

from samples import ping, invalid


@pytest.mark.skip(reason="Requires explicit check for disconnection")
@pytest.mark.asyncio
async def test_invalid_command_closes_connection(redis_client):
    """The server should close the connection after receiving an invalid command."""
    # TODO: add explicit check for disconnection
    await redis_client.send(
        invalid.COMMAND,
        expected_response=set.RESPONSE_OK,
    )


@pytest.mark.skip(reason="Requires explicit check for disconnection")
@pytest.mark.asyncio
async def test_valid_command_before_invalid_command(redis_client):
    """The server should return a response for a valid command received before an invalid command."""
    # TODO: add explicit check for disconnection
    await redis_client.send(
        ping.COMMAND_NO_ARGS + invalid.COMMAND,
        expected_response=ping.RESPONSE_NO_ARG,
    )
