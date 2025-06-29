##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## NetworkManager
##

import logging
from queue import Queue

from network.Socket import Socket
from network.Buffer import Buffer


class NetworkError(Exception):
    pass


class ServerDisconnectedError(NetworkError):
    pass


class NetworkManager:
    def __init__(self, sock: Socket, logger: logging.Logger = None) -> None:
        self._logger = logger or logging.getLogger(__name__)
        self._sock = sock

        self._sendBufferQueue: Queue[Buffer] = Queue()
        self._sendCommand = ""
        self._sendBuffer: Buffer = Buffer()

        self._recvBuffer: Buffer = Buffer()

    @property
    def logger(self) -> logging.Logger:
        return self._logger

    @property
    def sock(self) -> Socket:
        return self._sock

    def addToSendQueue(self, msg: str) -> None:
        self._sendBufferQueue.put(Buffer(msg.encode("utf-8"), len(msg)))
        self._logger.debug("Network - add message to sending queue: %s", msg)

    def send(self) -> Queue[str]:
        try:
            sendCommandQueue: Queue[str] = Queue()

            while self._sendBuffer.size > 0 or self._sendBufferQueue.empty() is False:
                if self._sendBuffer.size == 0:
                    self._sendBuffer = self._sendBufferQueue.get()

                message: bytes = self._sendBuffer.content[self._sendBuffer.offset :]
                sent: int = self._sock.send(message)

                if sent == 0:
                    raise ServerDisconnectedError("Server closed the connection.")
                self._logger.debug(
                    "Network - Sent data to server: %s", message[:sent].decode("utf-8")
                )
                self._sendBuffer.offset += sent

                if self._sendBuffer.offset >= self._sendBuffer.size:
                    self._sendBuffer = Buffer()

                self._sendCommand += message[:sent].decode("utf-8")
                while "\n" in self._sendCommand:
                    pos = self._sendCommand.find("\n")
                    full_command = self._sendCommand[:pos]
                    sendCommandQueue.put(full_command)
                    self._sendCommand = self._sendCommand[pos + 1 :]
            return sendCommandQueue
        except ServerDisconnectedError:
            self._logger.warning("Network - Server closed the connection.")
            raise
        except BrokenPipeError:
            self._logger.warning("Network - Server closed the connection.")
            raise ServerDisconnectedError("Server closed the connection.")
        except Exception as e:
            self._logger.debug("Network - Error send: %s", e)
            raise NetworkError("Error occurred") from e

    def receive(self) -> Queue[str]:
        try:
            receiveQueue: Queue[str] = Queue()
            receiveContent = self._sock.receive()

            if len(receiveContent) == 0:
                raise ServerDisconnectedError("Server closed the connection.")

            self._recvBuffer.content += receiveContent
            message: str = self._recvBuffer.content.decode("utf-8")
            lines: list[str] = message.split("\n")
            for line in lines[:-1]:
                receiveQueue.put(line)
            self._recvBuffer.content = lines[-1].encode("utf-8")
            self._recvBuffer.size = len(self._recvBuffer.content)
            return receiveQueue
        except ServerDisconnectedError:
            self._logger.warning("Network - Server closed the connection.")
            raise
        except Exception as e:
            self._logger.debug("Network - Error receive: %s", e)
            raise NetworkError("Error occurred") from e
