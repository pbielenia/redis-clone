import pytest

from samples import set


@pytest.mark.asyncio
async def test_set_new_key(redis_client):
    """SET should return OK when creating a new key."""
    await redis_client.send(
        set.COMMAND_NEW_KEY,
        expected_response=set.RESPONSE_OK,
    )


@pytest.mark.asyncio
async def test_set_existing_key(redis_client):
    """SET should return OK when overwriting an existing key."""
    await redis_client.send(
        set.COMMAND_NEW_KEY,
        expected_response=set.RESPONSE_OK,
    )
    await redis_client.send(
        set.COMMAND_NEW_VALUE,
        expected_response=set.RESPONSE_OK,
    )


@pytest.mark.asyncio
async def test_set_empty_value(redis_client):
    """SET should return OK when storing an empty value."""
    await redis_client.send(
        set.COMMAND_EMPTY_VALUE,
        expected_response=set.RESPONSE_OK,
    )


@pytest.mark.asyncio
async def test_set_binary_value(redis_client):
    """SET should return OK when storing a binary value."""
    await redis_client.send(
        set.COMMAND_BINARY_VALUE,
        expected_response=set.RESPONSE_OK,
    )


@pytest.mark.asyncio
async def test_set_case_insensitive(redis_client):
    """SET should return OK when sent using mixed-case letters."""
    await redis_client.send(
        set.COMMAND_NAME_MIXED_CASE,
        expected_response=set.RESPONSE_OK,
    )
