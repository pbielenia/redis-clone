import pytest

from samples import ping, echo, set, get


@pytest.mark.asyncio
async def test_mixed_commands_sequential(redis_client):
    """The server should process mixed commands sent sequentially and return the expected responses."""
    await redis_client.send(
        ping.COMMAND_NO_ARGS,
        expected_response=ping.RESPONSE_NO_ARG,
    )
    await redis_client.send(
        echo.COMMAND_ARG,
        expected_response=echo.RESPONSE_ARG,
    )
    await redis_client.send(
        set.COMMAND_NEW_KEY,
        expected_response=set.RESPONSE_OK,
    )
    await redis_client.send(
        get.COMMAND_NEW_KEY,
        expected_response=get.RESPONSE_NEW_KEY,
    )


@pytest.mark.asyncio
async def test_mixed_commands_pipelined(redis_client):
    """The server should process pipelined mixed commands and return the expected responses."""
    await redis_client.send(
        ping.COMMAND_NO_ARGS
        + echo.COMMAND_ARG
        + set.COMMAND_NEW_KEY
        + get.COMMAND_NEW_KEY,
        expected_response=(
            ping.RESPONSE_NO_ARG
            + echo.RESPONSE_ARG
            + set.RESPONSE_OK
            + get.RESPONSE_NEW_KEY
        ),
    )
