##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## Socket
##

import logging
import socket as s


class Socket:
    def __init__(self, logger: logging.Logger = None) -> None:
        self._logger = logger or logging.getLogger(__name__)
        self._sock = s.socket(s.AF_INET, s.SOCK_STREAM)
        self._port : int = 0
        self._host : str = ""

    def __del__(self) -> None:
        self._sock.close()
        self._logger.debug("Socket - Connection close")

    @property
    def sock(self) -> "Socket":
        return self._sock

    @property
    def logger(self) -> logging.Logger:
        return self._logger

    @property
    def port(self) -> int:
        return self._port

    @property
    def host(self) -> str:
        return self._host

    def connect(self, host, port) -> None:
        self._port = port
        self._host = host
        self._sock.connect((host, port))
        self._logger.debug("Socket - Connection to host %s in port %d", host, port)

    def send(self, content: bytes) -> int:
        sent: int = self._sock.send(content)
        self._logger.debug("Socket - Send %d bytes to server", len(content))
        return sent

    def receive(self) -> bytes:
        content: bytes = self._sock.recv(1080)
        if len(content) == 0:
            return content
        self._logger.debug(
            "Socket - Receive %d bytes from the server: %s", len(content), content
        )
        return content
