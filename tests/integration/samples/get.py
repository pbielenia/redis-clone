COMMAND_NONEXISTING_KEY = b"*2\r\n$3\r\nGET\r\n$11\r\nnonexisting\r\n"

COMMAND_NAME_MIXED_CASE = b"*2\r\n$3\r\ngET\r\n$9\r\nmixedcase\r\n"

# Corresponds to set.COMMAND_NEW_KEY
COMMAND_NEW_KEY = b"*2\r\n$3\r\nGET\r\n$6\r\nnewkey\r\n"
RESPONSE_NEW_KEY = b"$5\r\nvalue\r\n"

# Corresponds to set.COMMAND_NEW_VALUE
COMMAND_NEW_VALUE = b"*2\r\n$3\r\nGET\r\n$6\r\nnewkey\r\n"
RESPONSE_NEW_VALUE = b"$8\r\nnewvalue\r\n"

# Corresponds to set.COMMAND_EMPTY_VALUE
COMMAND_EMPTY_VALUE = b"*2\r\n$3\r\nGET\r\n$10\r\nemptyvalue\r\n"
RESPONSE_EMPTY_VALUE = b"$0\r\n\r\n"

# Corresponds to set.COMMAND_BINARY_VALUE
COMMAND_BINARY_VALUE = b"*2\r\n$3\r\nGET\r\n$11\r\nbinaryvalue\r\n"
RESPONSE_BINARY_VALUE = b"$7\r\nba\0ann\0\r\n"

RESPONSE_NO_KEY = b"$-1\r\n"
