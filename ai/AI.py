##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## AI
##

import logging
import threading
from queue import Queue

from game.Coord import Coord
from network.NetworkManager import NetworkManager, NetworkError, ServerDisconnectedError

class AI:
    def __init__(self, network : NetworkManager, teamName : str, logger : logging.Logger = None):
        self.logger : logging.Logger = logger or logging.getLogger(__name__)
        self.teamName : str = teamName
        self.network : NetworkManager = network

        self.clientId : str = ""
        self.mapSize : Coord = Coord()

        self.requestQueue : Queue[str] = Queue()
        self.respondQueue : Queue[str] = Queue()

        self.__stopProcess : bool = False

        self.listenThread : threading.Thread = threading.Thread(target=self.__receiveCommand)

    def sendCommand(self):
        commandQueue = self.network.send()
        while (commandQueue.empty() != True):
            self.requestQueue.put(commandQueue.get())

    def __receiveCommand(self):
        try:
            while (self.__stopProcess == False):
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
                self.sendCommand()
            elif (len(self.clientId) == 0):
                self.clientId = command
                self.requestQueue.get()
            else:
                list = command.split(" ")
                self.map = (int(list[0]), int(list[1]))
                break
    
    def start(self):
        pass

    def run(self):
        self.listenThread.start()
        self.__initSimulation()
        self.start()
        self.__stopProcess = True
        self.listenThread.join()
