COMMAND_NEW_KEY = b"*3\r\n$3\r\nSET\r\n$6\r\nnewkey\r\n$5\r\nvalue\r\n"

COMMAND_NEW_VALUE = b"*3\r\n$3\r\nSET\r\n$6\r\nnewkey\r\n$8\r\nnewvalue\r\n"

COMMAND_EMPTY_VALUE = b"*3\r\n$3\r\nSET\r\n$10\r\nemptyvalue\r\n$0\r\n\r\n"

COMMAND_BINARY_VALUE = b"*3\r\n$3\r\nSET\r\n$11\r\nbinaryvalue\r\n$7\r\nba\0ann\0\r\n"

COMMAND_NAME_MIXED_CASE = b"*3\r\n$3\r\nsET\r\n$9\r\nmixedcase\r\n$6\r\ntomato\r\n"

RESPONSE_OK = b"+OK\r\n"
