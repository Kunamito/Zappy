##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## AIBase
##


import logging
from network.NetworkManager import NetworkManager, NetworkError, ServerDisconnectedError
from enum import Enum
import random

from AI import AI
from game.Elevation import ELEVATION_TABLE, Resource
from game.Map import Map
from game.Coord import Coord

class AIState(Enum):
    SEARCH_FOOD = 0
    SEARCH_STONES = 1
    ELEVATION = 2
    INACTIVE = 3

class Direction(Enum):
    UP = (0, -1)
    RIGHT = (1, 0)
    DOWN = (0, 1)
    LEFT = (-1, 0)

class AIBase(AI):
    def __init__(self, network : NetworkManager, teamName : str, logger : logging.Logger = None):
        super().__init__(network, teamName, logger)
        self.currentState = AIState.INACTIVE
        self.level : int = 1
        self.inventory : dict[Resource, int] = {}
        self.position : Coord = Coord()
        self.direction : Direction = random.choice(list(Direction))
        self.map : Map = Map(self.mapSize.x, self.mapSize.y)
        self.connectNbr : int = -1
        self.run()

    def handleRequest(self):
        while (self.respondQueue.empty() != True):
            response : str = self.respondQueue.get()
            if response.startswith("message"):
                continue
            if response.startswith("dead"):
                continue

            request : str = self.requestQueue.get()

            for command in PROTOCOL_TABLE:
                if (request.split()[0] == command.name):
                    command.action(response)

        if self.currentState == AIState.SEARCH_FOOD:
            self.__handleSearchFood()
        elif self.currentState == AIState.SEARCH_STONES:
            self.__handleSearchStones()
        elif self.currentState == AIState.ELEVATION:
            self.__handleElevation()
        elif self.currentState == AIState.INACTIVE:
            pass

    def start(self):
        try:
            while (True):
                self.handleRequest()
                return
        except ServerDisconnectedError:
            print("Server close connection.")
        except NetworkError as e:
            print("Network error :", e)
        except Exception as e:
            print("Error occurred:", e)

    def __handleSearchFood(self):
        pass

    def __handleSearchStones(self):
        pass

    def __handleElevation(self):
        pass

    def __checkElevation(self) -> bool:
        for index, elevation in enumerate(ELEVATION_TABLE):
            elevInfo : dict[Resource, int] = elevation.getInfo()
            if (elevation.elevation == self.level + 1):
                for stone, quantity in elevInfo.items():
                    if (quantity <= 0):
                        continue
                    if (stone not in self.inventory or self.inventory[stone] < quantity):
                        return False
            if (len(ELEVATION_TABLE) == index - 1):
                return False
        return True

    def updateInventory(self, respond : str):
        stones : list[str] = respond[1:-1].split(", ")
        for elem in stones:
            items : list[str] = elem.split(" ")
            self.inventory[items[0]] += int(items[1])

    def __getVisionCoord(self) -> list[Coord]:
        vision : list[Coord] = []

        for unit in range(self.level + 1):
            for side in range(-unit, unit + 1):
                pos : Coord = (0, 0)
                if (self.direction == Direction.UP or self.direction == Direction.DOWN):
                    pos.x = (self.position.x + side) % self.mapSize.x
                    pos.y = (self.position.y + unit * self.direction) % self.mapSize.y
                else:
                    pos.x = (self.position.x + unit * self.direction) % self.mapSize.x
                    pos.y = (self.position.y + side) % self.mapSize.y
                vision.append(pos)
        return vision

    def updateTiles(self, respond : str):
        elements : list[str] = respond[1:-1].split(",")
        vision : list[Coord] = self.__getVisionCoord()

        for pos, tile in zip(vision, elements):
            resources : dict[Resource, int] = {}
            for item in tile.strip().split():
                resources[Resource(item)] += 1
            self.map.updateTiles(pos, resources)

    def moveForward(self, respond : str):
        if (self.direction == Direction.UP or self.direction == Direction.DOWN):
            self.position.y = (self.position.y + self.direction.y) % self.mapSize.y
        else:
            self.position.x = (self.position.x + self.direction.x) % self.mapSize.x

    def turnRight(self, respond : str):
        directions : list[Direction] = list(Direction)
        for index, dir in enumerate(directions, 1):
            if (dir == self.direction):
                self.direction = directions[((index + 1) % len(directions)) - 1]

    def turnLeft(self, respond : str):
        directions : list[Direction] = list(Direction)
        for index, dir in enumerate(directions, 1):
            if (dir == self.direction):
                self.direction = directions[((index - 1) % len(directions)) - 1]

    def broadcast(self, respond : str):
        pass

    def getConnectNbr(self, respond : str):
        self.connectNbr = int(respond)

    def fork(self, respond : str):
        pass

    def ejectPlayer(self, respond : str):
        if respond == "ko":
            return
        pass

    def takeObject(self, respond : str):
        if respond == "ko":
            return
        object : Resource = Resource(respond.split()[1])
        self.inventory[object] += 1

    def setObjectDown(self, respond : str):
        if respond == "ko":
            return
        object : Resource = Resource(respond.split()[1])
        self.inventory[object] -= 1

    def makeIncantation(self, respond : str):
        if respond == "ko":
            return
        self.level += 1

class ProtocolCommand():
    def __init__(self, name : str, action):
        self.name = name
        self.action = action

PROTOCOL_TABLE = [
    ProtocolCommand("Forward", AIBase.moveForward),
    ProtocolCommand("Right", AIBase.turnRight),
    ProtocolCommand("Left", AIBase.turnLeft),

    ProtocolCommand("Look", AIBase.updateTiles),
    ProtocolCommand("Inventory", AIBase.updateInventory),
    ProtocolCommand("Broadcast", AIBase.broadcast),

    ProtocolCommand("Connect_nbr", AIBase.getConnectNbr),
    ProtocolCommand("Fork", AIBase.fork),
    ProtocolCommand("Eject", AIBase.ejectPlayer),

    ProtocolCommand("Take", AIBase.takeObject),
    ProtocolCommand("Set", AIBase.setObjectDown),
    ProtocolCommand("Incantation", AIBase.makeIncantation)
]
