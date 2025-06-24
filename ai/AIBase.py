##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## AIBase
##


import logging
from enum import Enum
import random
from collections import defaultdict
import time

from network.NetworkManager import NetworkManager, NetworkError, ServerDisconnectedError
from network.Protocol import PROTOCOL_TABLE
from interfaces.IAI import IAI
from AIInit import AIInit
from game.Elevation import ELEVATION_TABLE, Resource
from game.Map import Map
from game.Direction import Direction
from game.Direction import DIRECTION_NUMBER
from utils.Coord import Coord
from utils.ResourceFinder import ResourceFinder
from collections.abc import Callable

class AIState(Enum):
    SEARCH_FOOD = 0
    SEARCH_STONES = 1
    ELEVATION = 2
    INACTIVE = 3

class AIBase(AIInit, IAI):
    def __init__(self, network : NetworkManager, teamName : str, logger : logging.Logger = None) -> None:
        super().__init__(network, teamName, logger)

        self._expectedResponses : int = 0

        self._currentState = AIState.SEARCH_FOOD
        self._previousState = None

        self._level: int = 1
        self._inventory: dict[Resource, int] = defaultdict(int)

        self._position: Coord = Coord()
        self._lastDirection : int = None
        self._direction: Direction = random.choice(list(Direction))
        self._map: Map = None

        self._connectNbr: int = None

        self.run()

    @property
    def expectedResponses(self) -> int:
        return self._expectedResponses

    @expectedResponses.setter
    def expectedResponses(self, value: int) -> None:
        self._expectedResponses = value

    @property
    def currentState(self) -> AIState:
        return self._currentState

    @currentState.setter
    def currentState(self, value: AIState) -> None:
        self._currentState = value

    @property
    def previousState(self) -> AIState:
        return self._previousState

    @previousState.setter
    def previousState(self, value: AIState) -> None:
        self._previousState = value

    @property
    def inventory(self) -> dict:
        return self._inventory

    @inventory.setter
    def inventory(self, value: dict) -> None:
        self._inventory = value

    @property
    def level(self) -> int:
        return self._level

    @level.setter
    def level(self, value: int) -> None:
        self._level = value

    @property
    def position(self) -> Coord:
        return self._position

    @position.setter
    def position(self, value: Coord) -> None:
        self._position = value

    @property
    def lastDirection(self) -> int:
        return self._lastDirection

    @lastDirection.setter
    def lastDirection(self, value: int) -> None:
        self._lastDirection = value

    @property
    def direction(self) -> Direction:
        return self._direction

    @direction.setter
    def direction(self, value: Direction) -> None:
        self._direction = value

    @property
    def map(self) -> Map:
        return self._map

    @map.setter
    def map(self, value: Map) -> None:
        self._map = value

    @property
    def connectNbr(self) -> int:
        return self._connectNbr

    @connectNbr.setter
    def connectNbr(self, value: int) -> None:
        self._connectNbr = value

    def __handleBroadcast(self, response : str):
        parts = response.split(",", 1)
        if len(parts) == 2:
            directionStr = parts[0].strip()
            messageStr = parts[1].strip()
            direction = int(directionStr.split()[1])
            if messageStr == "Elevation":
                self._lastDirection = direction
                self._currentState = AIState.ELEVATION

    def __handleRequest(self) -> None:
        while (not self.respondQueue.empty()):
            response : str = self.respondQueue.get()
            if response.startswith("message"):
                self.__handleBroadcast(response)
                continue
            if response.startswith("dead"):
                self.stopProcess = True
                self._currentState = AIState.INACTIVE
                return
            if response.startswith("Elevation"):
                self._currentState = AIState.INACTIVE
                continue
            if response.startswith("Current level") and self.expectedResponses == 0:
                self._currentState = self._previousState
                self._previousState = None
                self.level += 1
                self.logger.debug(" - %s -\n\tAI - Elevation suffered: %d -> %d", self.clientId, self.level - 1, self.level)
                continue

            if (self.expectedResponses == 0):
                return
            self._expectedResponses -= 1
            request : str = self.requestQueue.get()
            print(request)

            for command, action in PROTOCOL_TABLE.items():
                if (request.split()[0] == command):
                    self.logger.debug(" - %s -\n\tAI - handle command: %s", self.clientId, command)
                    action(self, response, request)
            if self._previousState is not None and self._expectedResponses == 0:
                self._currentState = self._previousState
                self._previousState = None
                self._expectedResponses += 1
                self.network.addToSendQueue("Look\n")
                self._expectedResponses += 1
                self.network.addToSendQueue("Inventory\n")
                self.map.updateTrust()

    def __handleState(self) -> None:
        if self._currentState == AIState.SEARCH_FOOD:
            self.__handleSearchFood()
        elif self._currentState == AIState.SEARCH_STONES:
            self.__handleSearchStones()
        elif self._currentState == AIState.ELEVATION:
            self.__handleElevation()
        elif self._currentState == AIState.INACTIVE:
            return

        print(self._currentState)
        self.__handleSetState()
        self._previousState = self._currentState
        self._currentState = AIState.INACTIVE

    def _start(self) -> None:
        try:
            self._map = Map(self.mapSize.x,self.mapSize.y)
            while (not self.stopProcess):
                self.__handleRequest()
                self.__handleState()
                self._sendCommand()
        except ServerDisconnectedError:
            print("Server close connection.")
        except NetworkError as e:
            print("Network error :", e)
        except Exception as e:
            print("Error occurred:", e)

    def __handleSetState(self) -> None:
        print(self.inventory[Resource.FOOD])
        if self.inventory[Resource.FOOD] < 3:
            self._currentState = AIState.SEARCH_FOOD
            return
        if not self.__checkElevation():
            self._currentState = AIState.SEARCH_STONES
            return
        else:
            self._currentState = AIState.ELEVATION
            return

    def __handleSearchFood(self) -> None:
        finder = ResourceFinder(self, [Resource.FOOD])
        targetCoord : Coord = finder.findBestTile()

        if targetCoord == None:
            self._expectedResponses += 1
            self.network.addToSendQueue("Forward\n")
            return

        actions = finder.getAction(targetCoord)
        nbActions : int = actions.count("\n")
        self._expectedResponses += nbActions
        self.network.addToSendQueue(actions)

    def __getNeededStones(self) -> list[Resource]:
        neededStone : list[Resource] = list()

        for elevation in ELEVATION_TABLE:
            elevInfo : dict[Resource, int] = elevation.getInfo()
            if (elevation.elevation == self._level + 1):
                for stone, quantity in elevInfo.items():
                    if (quantity <= 0):
                        continue
                    if (self._inventory[stone] < quantity):
                        neededStone.append(stone)
        return neededStone

    def __handleSearchStones(self) -> None:
        neededStone : list[Resource] = self.__getNeededStones()
        finder = ResourceFinder(self, neededStone)
        targetCoord : Coord = finder.findBestTile()

        if targetCoord == None:
            self._expectedResponses += 1
            self.network.addToSendQueue("Forward\n")
            return

        actions = finder.getAction(targetCoord)
        nbActions : int = actions.count("\n")
        self._expectedResponses += nbActions
        self.network.addToSendQueue(actions)

    def __handleElevation(self) -> None:
        print("current level", self.level)
        if (self._lastDirection == None):
            if (self.map.tiles[self.position].resources[Resource.PLAYER] >= ELEVATION_TABLE[self.level - 1].nbPlayer):
                self._expectedResponses += 1
                #déposer les pierres
                self.network.addToSendQueue("Incantation\n")
                return
            text : str = "Elevation"
            self._expectedResponses += 1
            self.network.addToSendQueue("Broadcast " + text + "\n")
        else:
            if (self.map.tiles[self.position].resources[Resource.PLAYER] >= 1):
                self._currentState = AIState.INACTIVE
                return
            for iterator, _ in DIRECTION_NUMBER:
                if iterator == self._lastDirection:
                    self.network.addToSendQueue(DIRECTION_NUMBER[iterator][1])
                    self._expectedResponses += DIRECTION_NUMBER[iterator][1].count('\n')


    def __checkElevation(self) -> bool:
        for index, elevation in enumerate(ELEVATION_TABLE):
            elevInfo : dict[Resource, int] = elevation.getInfo()
            if (elevation.elevation == self._level + 1):
                for stone, quantity in elevInfo.items():
                    if (quantity <= 0):
                        continue
                    if (stone not in self._inventory or self._inventory[stone] < quantity):
                        return False
            if (len(ELEVATION_TABLE) == index - 1):
                return False
        return True
