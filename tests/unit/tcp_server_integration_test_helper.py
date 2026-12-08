#!/usr/bin/env python3

import socket
import threading
import time

HOST_ADDRESS = "127.0.0.1"
HOST_PORT = 6379


def run_tcp_client(port):
    s = socket.socket()
    s.connect(("127.0.0.1", port))

    while True:
        s.sendall(b"PING\n")
        time.sleep(5)


def receive_messages(connection):
    while True:
        try:
            data = connection.recv(1024)
            if not data:
                print("Connected closed by server")
                break
            print(f"Received: {data.decode()}")
        except Exception as e:
            print(f"Receiving error: {e}")
            break


def send_messages(connection):
    counter = 1
    time.sleep(0.5)
    while True:
        try:
            # message = f"Ping {counter}"
            # *2\r\n$4\r\nECHO\r\n$3\r\nhey\r\n
            message = "*2\r\n$4\r\nECHO\r\n$3\r\nhey\r\n"
            connection.sendall(message.encode())
            print(f"Sent: {message}")
            counter += 1
            time.sleep(2.5)
        except Exception as e:
            print(f"Sending error: {e}")
            break


def main():
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as connection:
        connection.connect((HOST_ADDRESS, HOST_PORT))
        print("Connected to server")

        recv_thread = threading.Thread(target=receive_messages, args=(connection,))
        recv_thread.daemon = True
        recv_thread.start()

        send_messages(connection)


if __name__ == "__main__":
    main()
