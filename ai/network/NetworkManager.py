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

class NetworkError(Exception): pass
class ServerDisconnectedError(NetworkError): pass

class NetworkManager:
    def __init__(self, sock : Socket, logger : logging.Logger):
        self.logger = logger or logging.getLogger(__name__)
        self.sock = sock

        self.sendBufferQueue : Queue[Buffer] = Queue()
        self.sendCommand = ""
        self.sendBuffer : Buffer = Buffer()

        self.recvBuffer : Buffer = Buffer()


    def addToSendQueue(self, msg : str):
        self.sendBufferQueue.put(Buffer(msg.encode("utf-8"), len(msg)))
        self.logger.debug("Network - add message to sending queue: %s", msg)

    def send(self) -> Queue[str]:
        try:
            sendCommandQueue : Queue[str] = Queue()
            while (self.sendBuffer.size > 0 or self.sendBufferQueue.empty() == False):
                if (self.sendBuffer.size == 0):
                    self.sendBuffer = self.sendBufferQueue.get()
                msgLen = self.sendBuffer.size
                if self.sendBuffer.offset < msgLen:
                    message = self.sendBuffer.content[self.sendBuffer.offset:]
                    sent = self.sock.send(message)
                    if (sent == 0):
                        self.logger.warning("Network - Server closed the connection.")
                        raise ServerDisconnectedError("Server closed the connection.")
                    self.logger.debug("Network - Send data to server: %s", message.decode("utf-8"))
                    self.sendBuffer.offset += sent
                    if (self.sendBuffer.size == self.sendBuffer.offset):
                        self.sendBuffer = Buffer()
                    self.sendCommand += message.decode("utf-8")
                    pos = self.sendCommand.find('\n')
                    if (pos != -1):
                        sendCommandQueue.put(self.sendCommand[:pos])
                        self.sendCommand = self.sendCommand[pos + 1:]
            return sendCommandQueue
        except (ServerDisconnectedError):
            raise
        except Exception as e:
            self.logger.debug("Network - Error send: %s", e)
            raise NetworkError("Error occurred") from e

    def receive(self) -> Queue[str]:
        try:
            receiveQueue : Queue[str] = Queue()
            receiveContent = self.sock.receive()
            if (len(receiveContent) == 0):
                self.logger.warning("Network - Server closed the connection.")
                raise ServerDisconnectedError("Server closed the connection.")
            if (len(self.recvBuffer.content) > 0):
                self.recvBuffer.content += receiveContent
            else:
                self.recvBuffer.content = receiveContent
            message : str = self.recvBuffer.content.decode("utf-8")
            pos = message.find('\n')
            if (pos < 0):
                return receiveQueue
            while (pos >= 0):
                fullMessage = message[:pos]
                receiveQueue.put(fullMessage)
                self.recvBuffer.content = message[pos + 1:].encode("utf-8")
                self.recvBuffer.size = len(self.recvBuffer.content)
                message : str = self.recvBuffer.content.decode("utf-8")
                pos = message.find('\n')
            return receiveQueue
        except (ServerDisconnectedError):
            raise
        except Exception as e:
            self.logger.debug("Network - Error receive: %s", e)
            raise NetworkError("Error occurred") from e
