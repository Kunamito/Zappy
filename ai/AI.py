##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## AI
##

import logging
import threading
from queue import Queue
from network.NetworkManager import NetworkManager, NetworkError, ServerDisconnectedError
import time

class AI:
    def __init__(self, network : NetworkManager, teamName : str, logger : logging.Logger = None):
        self.logger : logging.Logger = logger or logging.getLogger(__name__)
        self.teamName : str = teamName
        self.map : tuple[int, int] = (0, 0)
        self.clientId : str = ""

        self.network : NetworkManager = network
        self.requestQueue : Queue[str] = Queue()
        self.respondQueue : Queue[str] = Queue()

        self.stopProcess : bool = False

        listenThread : threading.Thread = threading.Thread(target=self.__receiveCommand)
        listenThread.start()

        self.start()

        self.stopProcess = True
        listenThread.join()

    def __del__(self):
        pass

    def __sendCommand(self):
        commandQueue = self.network.send()
        while (commandQueue.empty() != True):
            self.requestQueue.put(commandQueue.get())

    def __receiveCommand(self):
        try:
            while (self.stopProcess == False):
                messageQueue : Queue[str] = self.network.receive()
                if (messageQueue.empty()):
                    continue
                while (messageQueue.empty() != True):
                    message = messageQueue.get()
                    self.respondQueue.put(message)

                    print ("Receive:", message)
        except ServerDisconnectedError:
            print("Server close connection.")
        except NetworkError as e:
            print("Network error :", e)
        except Exception as e:
            print("Error occurred:", e)

    def __initSimulation(self):
        command : str = ""
        while (True):
            if (self.respondQueue.empty()):
                continue
            command : str = self.respondQueue.get()
            if (command == "WELCOME"):
                self.network.addToSendQueue(self.teamName + "\n")
                self.__sendCommand()
            elif (len(self.clientId) == 0):
                self.clientId = command
                self.requestQueue.get()
            else:
                list = command.split(" ")
                self.map = (int(list[0]), int(list[1]))
                break

    def handleRequest(self):
        while (self.respondQueue.empty() != True):
            break

    def start(self):
        try:
            self.__initSimulation()
            while (True):
                self.network.addToSendQueue("Hello\nokkkkk\n")
                self.network.addToSendQueue("my")
                self.network.addToSendQueue("name")
                self.network.addToSendQueue("is")
                self.network.addToSendQueue("Gauthier\n")
                self.__sendCommand()

                self.handleRequest()
                return
        except ServerDisconnectedError:
            print("Server close connection.")
        except NetworkError as e:
            print("Network error :", e)
        except Exception as e:
            print("Error occurred:", e)
