import pytest

from samples import set, get


@pytest.mark.asyncio
async def test_set_get_roundtrip(redis_client):
    """SET should store a value that can subsequently be retrieved using GET."""
    await redis_client.send(
        set.COMMAND_NEW_KEY,
        expected_response=set.RESPONSE_OK,
    )
    await redis_client.send(
        get.COMMAND_NEW_KEY,
        expected_response=get.RESPONSE_NEW_KEY,
    )


@pytest.mark.asyncio
async def test_get_empty_value(redis_client):
    """GET should return an empty bulk string for a key storing an empty value."""
    await redis_client.send(
        set.COMMAND_EMPTY_VALUE,
        expected_response=set.RESPONSE_OK,
    )
    await redis_client.send(
        get.COMMAND_EMPTY_VALUE,
        expected_response=get.RESPONSE_EMPTY_VALUE,
    )


@pytest.mark.asyncio
async def test_get_binary_value(redis_client):
    """GET should return the exact binary value stored under a key."""
    await redis_client.send(
        set.COMMAND_BINARY_VALUE,
        expected_response=set.RESPONSE_OK,
    )
    await redis_client.send(
        get.COMMAND_BINARY_VALUE,
        expected_response=get.RESPONSE_BINARY_VALUE,
    )


@pytest.mark.asyncio
async def test_set_overwrites_existing_value_sequential(redis_client):
    """SET should overwrite an existing value when commands are sent sequentially."""
    # Nadpisanie wartości i odczyt nowej wartości
    await redis_client.send(
        set.COMMAND_NEW_KEY,
        expected_response=set.RESPONSE_OK,
    )
    await redis_client.send(
        get.COMMAND_NEW_KEY,
        expected_response=get.RESPONSE_NEW_KEY,
    )
    await redis_client.send(
        set.COMMAND_NEW_VALUE,
        expected_response=set.RESPONSE_OK,
    )
    await redis_client.send(
        get.COMMAND_NEW_VALUE,
        expected_response=get.RESPONSE_NEW_VALUE,
    )


@pytest.mark.asyncio
async def test_set_overwrites_existing_value_pipelined(redis_client):
    """SET should overwrite an existing value when commands are pipelined."""
    await redis_client.send(
        set.COMMAND_NEW_KEY
        + get.COMMAND_NEW_KEY
        + set.COMMAND_NEW_VALUE
        + get.COMMAND_NEW_VALUE,
        expected_response=(
            set.RESPONSE_OK
            + get.RESPONSE_NEW_KEY
            + set.RESPONSE_OK
            + get.RESPONSE_NEW_VALUE
        ),
    )
