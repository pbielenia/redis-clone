import pytest


@pytest.mark.skip(reason="Requires support for multiple clients in tests.")
@pytest.mark.asyncio
async def test_multiple_clients_independent(redis_client):
    """Multiple clients should be able to execute commands independently."""
    # TODO: add support for multiple clients

    # scenario:
    # 1. Client A: SET a b - ok
    # 2. Client A: GET a - b
    # 3. Client B: GET a - b
    # 4. Client B: SET a c - ok
    # 5. Client A: GET a - c
    pass


@pytest.mark.skip(
    reason="Requires explicit check for disconnection. Requires support for multiple clients in tests"
)
@pytest.mark.asyncio
async def test_invalid_command_does_not_affect_other_clients(redis_client):
    """An invalid command from one client should not affect other clients."""
    # TODO: add explicit check for disconnec
    # TODO: add support for multiple clientstion

    # scenario:
    # 1. Client A: SET a b - ok
    # 2. Client A: foobar - disconnects
    # 3. Client B: GET a - b
    pass
