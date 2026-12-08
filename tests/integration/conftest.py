import socket
import subprocess
import time

import pytest
import pytest_asyncio

from tests.integration.redis_client import RedisClient


@pytest.fixture(scope="session")
def redis_server():
    # Find an available port.
    with socket.socket() as sock:
        sock.bind(("127.0.0.1", 0))
        port = sock.getsockname()[1]

    # Start Redis server.
    process = subprocess.Popen(
        ["build/Debug/redis-server", "--port", str(port)],
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
    )

    # Wait until the server is ready.
    deadline = time.monotonic() + 5
    while time.monotonic() < deadline:
        if process.poll() is not None:
            raise RuntimeError("Redis server terminated unexpectedly")

        try:
            with socket.create_connection(("127.0.0.1", port), timeout=0.2):
                break
        except OSError:
            time.sleep(0.1)

    else:
        process.terminate()
        raise RuntimeError("Redis server did not start")

    yield port

    process.terminate()

    try:
        stdout, _ = process.communicate(timeout=5)
    except subprocess.TimeoutExpired:
        process.kill()
        stdout, _ = process.communicate()

    print(stdout)

    try:
        process.wait(timeout=5)
    except subprocess.TimeoutExpired:
        process.kill()
        process.wait()


@pytest_asyncio.fixture
async def redis_client(redis_server):
    client = await RedisClient.connect("127.0.0.1", redis_server)

    yield client

    await client.disconnect()
