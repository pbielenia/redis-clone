import pytest


@pytest.mark.asyncio
async def test_ping_single(redis_client):
    await redis_client.send(
        b"PING\r\n",
        expected_response=b"+PONG\r\n",
    )


async def test_ping_multiple(redis_client):
    await redis_client.send(
        b"PING\r\n",
        expected_response=b"+PONG\r\n",
    )
    await redis_client.send(
        b"PING\r\n",
        expected_response=b"+PONG\r\n",
    )
    await redis_client.send(
        b"PING\r\nPING\r\n",
        expected_response=b"+PONG\r\n+PONG\r\n",
    )
