##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## Socket
##

import logging
import socket as s

class Socket:
    def __init__(self, logger : logging.Logger = None):
        self.logger = logger or logging.getLogger(__name__)
        self.sock = s.socket(s.AF_INET, s.SOCK_STREAM)

    def __del__(self):
        self.sock.close()
        self.logger.debug("Socket - Connection close")

    def connect(self, host, port):
        self.sock.connect((host, port))
        self.logger.debug("Socket - Connection to host %s in port %d", host, port)

    def send(self, content : bytes) -> int:
        sent = self.sock.send(content)
        self.logger.debug("Socket - Send %d bytes to server", len(content))
        return sent

    def receive(self) -> bytes:
        content = self.sock.recv(1080)
        if len(content) == 0:
            return content
        self.logger.debug("Socket - Receive %d bytes from the server", len(content))
        return content
