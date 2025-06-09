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
    def __init__(self, sock : Socket, logger : logging.Logger = None):
        self.logger = logger or logging.getLogger(__name__)
        self.sock = sock

        self.__sendBufferQueue : Queue[Buffer] = Queue()
        self.__sendCommand = ""
        self.__sendBuffer : Buffer = Buffer()

        self.__recvBuffer : Buffer = Buffer()

    def addToSendQueue(self, msg : str):
        self.__sendBufferQueue.put(Buffer(msg.encode("utf-8"), len(msg)))
        self.logger.debug("Network - add message to sending queue: %s", msg)

    def send(self) -> Queue[str]:
        try:
            sendCommandQueue: Queue[str] = Queue()

            while self.__sendBuffer.size > 0 or self.__sendBufferQueue.empty() == False:
                if self.__sendBuffer.size == 0:
                    self.__sendBuffer = self.__sendBufferQueue.get()

                message: bytes = self.__sendBuffer.content[self.__sendBuffer.offset:]
                sent: int = self.sock.send(message)

                if sent == 0:
                    self.logger.warning("Network - Server closed the connection.")
                    raise ServerDisconnectedError("Server closed the connection.")
                self.logger.debug("Network - Sent data to server: %s", message[:sent].decode("utf-8"))
                self.__sendBuffer.offset += sent

                if self.__sendBuffer.offset >= self.__sendBuffer.size:
                    self.__sendBuffer = Buffer()

                self.__sendCommand += message[:sent].decode("utf-8")
                while '\n' in self.__sendCommand:
                    pos = self.__sendCommand.find('\n')
                    full_command = self.__sendCommand[:pos]
                    sendCommandQueue.put(full_command)
                    self.__sendCommand = self.__sendCommand[pos + 1:]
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
    
            self.__recvBuffer.content += receiveContent
            message : str = self.__recvBuffer.content.decode("utf-8")
            lines = message.split('\n')
            for line in lines[:-1]:
                receiveQueue.put(line)
            self.__recvBuffer.content = lines[-1].encode("utf-8")
            self.__recvBuffer.size = len(self.__recvBuffer.content)
            return receiveQueue
        except (ServerDisconnectedError):
            raise
        except Exception as e:
            self.logger.debug("Network - Error receive: %s", e)
            raise NetworkError("Error occurred") from e
