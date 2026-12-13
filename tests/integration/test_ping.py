import pytest

from samples import ping


@pytest.mark.asyncio
async def test_ping_single(redis_client):
    """PING should return PONG when sent without arguments."""
    await redis_client.send(
        ping.COMMAND_NO_ARGS,
        expected_response=ping.RESPONSE_NO_ARG,
    )


async def test_ping_sequential(redis_client):
    """PING should return PONG for each command sent sequentially."""
    await redis_client.send(
        ping.COMMAND_NO_ARGS,
        expected_response=ping.RESPONSE_NO_ARG,
    )
    await redis_client.send(
        ping.COMMAND_NO_ARGS,
        expected_response=ping.RESPONSE_NO_ARG,
    )


async def test_ping_pipelined(redis_client):
    """PING should return PONG for each command sent in a single request."""
    await redis_client.send(
        ping.COMMAND_NO_ARGS + ping.COMMAND_NO_ARGS,
        expected_response=ping.RESPONSE_NO_ARG + ping.RESPONSE_NO_ARG,
    )


async def test_ping_with_argument(redis_client):
    """PING should return the provided argument."""
    await redis_client.send(
        ping.COMMAND_ARG,
        expected_response=ping.RESPONSE_ARG,
    )


async def test_ping_with_empty_argument(redis_client):
    """PING should return an empty response when given an empty argument."""
    await redis_client.send(
        ping.COMMAND_ARG_EMPTY, expected_response=ping.RESPONSE_ARG_EMPTY
    )


async def test_ping_with_binary_argument(redis_client):
    """PING should return binary data unchanged when given a binary argument."""
    await redis_client.send(
        ping.COMMAND_ARG_BINARY,
        expected_response=ping.RESPONSE_ARG_BINARY,
    )


async def test_ping_case_insensitive(redis_client):
    """PING should return PONG when sent using mixed-case letters."""
    await redis_client.send(
        ping.COMMAND_NAME_MIXED_CASE,
        expected_response=ping.RESPONSE_NAME_MIXED_CASE,
    )
