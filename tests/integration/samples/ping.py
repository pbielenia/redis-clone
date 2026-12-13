COMMAND_NO_ARGS = b"*1\r\n$4\r\nPING\r\n"
RESPONSE_NO_ARG = b"+PONG\r\n"

COMMAND_ARG = b"*2\r\n$4\r\nPING\r\n$7\r\nmessage\r\n"
RESPONSE_ARG = b"$7\r\nmessage\r\n"

COMMAND_ARG_EMPTY = b"*2\r\n$4\r\nPING\r\n$0\r\n\r\n"
RESPONSE_ARG_EMPTY = b"$0\r\n\r\n"

COMMAND_ARG_BINARY = b"*2\r\n$4\r\nPING\r\n$5\r\nap\0l\0\r\n"
RESPONSE_ARG_BINARY = b"$5\r\nap\0l\0\r\n"

COMMAND_NAME_MIXED_CASE = b"*1\r\n$4\r\npiNg\r\n"
RESPONSE_NAME_MIXED_CASE = b"+PONG\r\n"
