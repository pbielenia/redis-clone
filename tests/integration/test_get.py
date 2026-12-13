import pytest

from samples import get


@pytest.mark.asyncio
async def test_get_nonexistent_key(redis_client):
    """GET should return a null bulk string for a nonexistent key."""
    await redis_client.send(
        get.COMMAND_NONEXISTING_KEY,
        expected_response=get.RESPONSE_NO_KEY,
    )


@pytest.mark.asyncio
async def test_get_case_insensitive(redis_client):
    """GET should return a null bulk string for a nonexistent key when sent using mixed-case letters."""
    await redis_client.send(
        get.COMMAND_NAME_MIXED_CASE,
        expected_response=get.RESPONSE_NO_KEY,
    )
