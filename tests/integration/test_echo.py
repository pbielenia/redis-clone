import pytest

from samples import echo


@pytest.mark.asyncio
async def test_echo_single(redis_client):
    """ECHO should return the provided argument."""
    await redis_client.send(
        echo.COMMAND_ARG,
        expected_response=echo.RESPONSE_ARG,
    )


async def test_echo_with_empty_argument(redis_client):
    """ECHO should return an empty response when given an empty argument."""
    await redis_client.send(
        echo.COMMAND_ARG_EMPTY,
        expected_response=echo.RESPONSE_ARG_EMPTY,
    )


@pytest.mark.asyncio
async def test_echo_with_binary_argument(redis_client):
    """ECHO should return binary data unchanged when given a binary argument."""
    await redis_client.send(
        echo.COMMAND_ARG_BINARY,
        expected_response=echo.RESPONSE_ARG_BINARY,
    )


@pytest.mark.asyncio
async def test_echo_case_insensitive(redis_client):
    """ECHO should return the provided argument when sent using mixed-case letters."""
    await redis_client.send(
        echo.COMMAND_NAME_MIXED_CASE,
        expected_response=echo.RESPONSE_NAME_MIXED_CASE,
    )
