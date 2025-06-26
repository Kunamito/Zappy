##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## AI
##

import logging
import threading
from queue import Queue

from utils.Coord import Coord
from network.NetworkManager import NetworkManager, NetworkError, ServerDisconnectedError


class AIInit:
    def __init__(
        self, network: NetworkManager, teamName: str, logger: logging.Logger = None
    ) -> None:
        self._logger: logging.Logger = logger or logging.getLogger(__name__)
        self._teamName: str = teamName
        self._network: NetworkManager = network

        self._clientId: str = ""
        self._mapSize: Coord = Coord()

        self.__requestQueue: Queue[str] = Queue()
        self.__respondQueue: Queue[str] = Queue()

        self._stopProcess: bool = False

        self.__listenThread: threading.Thread = threading.Thread(
            target=self.__receiveCommand
        )

    @property
    def logger(self) -> logging.Logger:
        return self._logger

    @property
    def teamName(self) -> str:
        return self._teamName

    @property
    def network(self) -> NetworkManager:
        return self._network

    @property
    def clientId(self) -> str:
        return self._clientId

    @clientId.setter
    def clientId(self, value: str) -> None:
        self._clientId = value

    @property
    def mapSize(self) -> Coord:
        return self._mapSize

    @mapSize.setter
    def mapSize(self, value: Coord) -> None:
        self._mapSize = value

    @property
    def requestQueue(self) -> Queue:
        return self.__requestQueue

    @property
    def respondQueue(self) -> Queue:
        return self.__respondQueue

    @property
    def stopProcess(self) -> bool:
        return self._stopProcess

    @stopProcess.setter
    def stopProcess(self, value: bool) -> None:
        self._stopProcess = value

    def _sendCommand(self) -> None:
        commandQueue = self._network.send()
        while not commandQueue.empty():
            self.__requestQueue.put(commandQueue.get())

    def __receiveCommand(self) -> None:
        try:
            while not self._stopProcess:
                messageQueue: Queue[str] = self._network.receive()
                if messageQueue.empty():
                    continue
                while not messageQueue.empty():
                    message = messageQueue.get()
                    ##Temporaire parce que pas beau
                    if message == "dead":
                        self._stopProcess = True
                        return
                    ##
                    self.__respondQueue.put(message)
                    

                    # print("Receive:", message)
        except ServerDisconnectedError:
            self._stopProcess = True
            print("Server close connection.")
        except NetworkError as e:
            print("Network error :", e)
        except Exception as e:
            print("Error occurred:", e)

    def __initSimulation(self) -> None:
        command: str = ""
        while True:
            if self.__respondQueue.empty():
                continue
            command: str = self.__respondQueue.get()
            if command == "WELCOME":
                self._network.addToSendQueue(self._teamName + "\n")
                self._sendCommand()
            elif len(self._clientId) == 0:
                self._clientId = command
                self.__requestQueue.get()
            else:
                coord: list[str] = command.split(" ")
                self._mapSize = Coord(int(coord[0]), int(coord[1]))
                break

    def _start(self) -> None:
        pass

    def run(self) -> None:
        self.__listenThread.start()
        self.__initSimulation()
        self._start()
        self._stopProcess = True
        self.__listenThread.join()
