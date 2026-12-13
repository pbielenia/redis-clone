import pytest


@pytest.mark.skip(
    reason="Requires deterministic TCP fragmentation. RedisClient does not accept empty expected_response."
)
@pytest.mark.asyncio
async def test_command_received_in_fragments(redis_client):
    """The server should correctly process a command received in multiple fragments."""
    # TODO: sleep(0.1)?
    # TODO RedisClient does not accept empty expected_response
    pass


@pytest.mark.skip(reason="RedisClient does not accept empty expected_response.")
@pytest.mark.asyncio
async def test_incomplete_command_waits_for_remaining_data(redis_client):
    """The server should wait for the remaining data when receiving an incomplete command."""
    # TODO RedisClient does not accept empty expected_response
    pass


@pytest.mark.skip(reason="RedisClient does not accept empty expected_response.")
@pytest.mark.asyncio
async def test_empty_input(redis_client):
    """The server should handle an empty input without producing a response."""
    # TODO RedisClient does not accept empty expected_response
    pass
