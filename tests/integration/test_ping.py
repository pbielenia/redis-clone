import pytest


@pytest.mark.asyncio
async def test_ping(redis_client):
    await redis_client.send(
        b"PING\r\n",
        expected_response=b"+PONG\r\n",
    )
