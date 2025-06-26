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
import subprocess

from network.NetworkManager import NetworkManager, NetworkError, ServerDisconnectedError
from network.Protocol import PROTOCOL_TABLE
from interfaces.IAI import IAI
from AIInit import AIInit
from game.Elevation import ELEVATION_TABLE, Resource
from game.Map import Map
from game.Direction import Direction
from utils.Coord import Coord
from utils.ResourceFinder import ResourceFinder
from utils.BroadcastFollower import BroadcastFollower
from utils.Binary import BinaryInfo

class AIState(Enum):
    SEARCH_FOOD = 0
    SEARCH_STONES = 1
    ELEVATION = 2
    FOLLOW_ELEVATION = 3
    INACTIVE = 4

class AIBase(AIInit, IAI):
    def __init__(self, network : NetworkManager, teamName : str, logger : logging.Logger = None) -> None:
        super().__init__(network, teamName, logger)

        self._expectedResponses : int = 0

        self._currentState = AIState.SEARCH_FOOD
        self._previousState = None

        self._level: int = 1
        self._inventory: dict[Resource, int] = defaultdict(int)
        self._position: Coord = Coord()
        self._direction: Direction = Direction.UP
        self._map: Map = None

        self._timeLeftFork = 0
        self._connectNbr: int = None

        self._wantFood : int = 10
        self._finder : ResourceFinder = ResourceFinder(self, [Resource.FOOD])
        self._follower: BroadcastFollower = BroadcastFollower(self)

        self._launchElevation : bool = False

        self._binaryinfo : BinaryInfo = BinaryInfo(network.sock.port, network.sock.host, self.teamName)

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

    @property
    def launchElevation(self) -> bool:
        return self._launchElevation

    @launchElevation.setter
    def launchElevation(self, value: bool) -> None:
        self._launchElevation = value

    def _connectIA(self) -> None:
        while self.connectNbr > 0 :
            subprocess.run(str(self._binaryinfo))
            self.connectNbr -= 1

    def _start(self) -> None:
        try:
            print(self._binaryinfo)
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
                if (self._launchElevation == False):
                    self._previousState = self._currentState
                    self._currentState = AIState.INACTIVE
                continue

            if response.startswith("Current") and self._launchElevation == False:
                self._previousState = AIState.SEARCH_FOOD
                self.level += 1
                self.logger.debug(" - %s -\n\tAI - Elevation suffered: %d -> %d", self.clientId, self.level - 1, self.level)
                continue

            if (self._expectedResponses == 0):
                return
            self._expectedResponses -= 1
            self.__handleServerResponse(response)

    def __handleServerResponse(self, response : str) -> None:
        request : str = self.requestQueue.get()
        print("\nrequest: {}\nresponse: {}".format(request, response))

        for command, action in PROTOCOL_TABLE.items():
            if (request.split()[0] == command):
                try:
                    action(self, response, request)
                except Exception as e:
                    self.logger.warning(" - %s -\n\tAI - Error occurred: %s", e, self.clientId, command)
                self.logger.debug(" - %s -\n\tAI - handle command: %s", self.clientId, command)

        if self._previousState is not None and self._expectedResponses == 0:
            self._currentState = self._previousState
            self._previousState = None

            if (self._currentState is not AIState.FOLLOW_ELEVATION):
                self._expectedResponses += 1
                self.network.addToSendQueue("Look\n")
            self._expectedResponses += 1
            self.network.addToSendQueue("Inventory\n")
            self._map.updateTrust()
            self._timeLeftFork = max(self._timeLeftFork - 0.01, self._timeLeftFork)

    def __handleBroadcast(self, response : str) -> None:
        parts = response.split(",", 1)
        if len(parts) == 2:
            directionStr = parts[0].strip()
            messageStr = parts[1].strip()
            direction = int(directionStr.split()[1])
            if messageStr.startswith("ElevationInProgress"):
                level = int(messageStr.split(":")[1])
                if level == self.level and self._currentState is not AIState.ELEVATION:
                    if self._follower.wait:
                        self._follower.setDirection(direction)
                        self._follower.computeTarget()
            if messageStr.startswith("ElevationCancelled"):
                level = int(messageStr.split(":")[1])
                if level == self.level:
                    self._follower = BroadcastFollower(self)

    def __handleState(self) -> None:
        if self._currentState == AIState.SEARCH_FOOD:
            self.__handleSearchFood()
        elif self._currentState == AIState.SEARCH_STONES:
            self.__handleSearchStones()
        elif self._currentState == AIState.ELEVATION:
            self.__handleElevation()
        elif self._currentState == AIState.FOLLOW_ELEVATION:
            self.__followBroadcast()
        elif self._currentState == AIState.INACTIVE:
            return

        print(self._currentState)
        self.__handleSetState()

        if (self._previousState == AIState.ELEVATION and self._currentState != AIState.ELEVATION):
            text = "ElevationCancelled:{}".format(self._level)
            self._expectedResponses += 1
            self.network.addToSendQueue("Broadcast " + text + "\n")

        self._previousState = self._currentState
        self._currentState = AIState.INACTIVE

    def __handleSetState(self) -> None:
        self._previousState = self._currentState

        if self._inventory[Resource.FOOD] < self._wantFood:
            if (self._currentState is AIState.SEARCH_FOOD):
                return
            self._currentState = AIState.SEARCH_FOOD
            self._wantFood = 10
            self._follower = BroadcastFollower(self)
            return

        elif self._follower.direction is not None:
            self._currentState = AIState.FOLLOW_ELEVATION
            self._wantFood = 4

        elif not self.__checkElevation() and self._currentState is not AIState.ELEVATION:
            if (self._currentState is AIState.SEARCH_STONES):
                return
            self._currentState = AIState.SEARCH_STONES
            self._wantFood = 7
            return

        else:
            self._currentState = AIState.ELEVATION
            self._wantFood = 4
            return

    def __handleSearchFood(self) -> None:
        self._finder.updateResource([Resource.FOOD])
        targetCoord : Coord = self._finder.findBestTile()

        if targetCoord == None:
            self._expectedResponses += 1
            self.network.addToSendQueue("Forward\n")
            return

        actions = self._finder.getAction(targetCoord)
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
        self._finder.updateResource(neededStone)
        targetCoord : Coord = self._finder.findBestTile()

        if targetCoord == None:
            self._expectedResponses += 1
            self.network.addToSendQueue("Forward\n")
            return

        actions = self._finder.getAction(targetCoord)
        nbActions : int = actions.count("\n")
        self._expectedResponses += nbActions
        self.network.addToSendQueue(actions)

    def __dropNeededStone(self) -> bool:
        for elevation in ELEVATION_TABLE:
            elevInfo : dict[Resource, int] = elevation.getInfo()
            if (elevation.elevation == self._level + 1):
                for index, info in enumerate(elevInfo.items()):
                    if (self.inventory[info[0]] == 0):
                        continue
                    for i in range(info[1]):
                        self._expectedResponses += 1
                        self.network.addToSendQueue("Set {}\n".format(info[0].value))

                    if (index != len(elevInfo) - 1):
                        return False
        return True

    def __handleElevation(self) -> None:
        if (self._timeLeftFork == 0):
            self._expectedResponses += 1
            self.network.addToSendQueue("Fork\n")
            self._timeLeftFork = 1
            return

        if (self._map.tiles[self._position].resources[Resource.PLAYER] >= ELEVATION_TABLE[self._level - 1].nbPlayer):
            if (self.__dropNeededStone()):
                self._expectedResponses += 1
                self.network.addToSendQueue("Incantation\n")
                self._currentState = AIState.INACTIVE
                self._previousState = None
                self._launchElevation = True
            return

        text = "ElevationInProgress:{}".format(self._level)
        self._expectedResponses += 1
        self.network.addToSendQueue("Broadcast " + text + "\n")

    def __followBroadcast(self) -> None:
        actions: str = self._follower.getActions()

        nbActions = actions.count("\n")
        self._expectedResponses += nbActions
        self.network.addToSendQueue(actions)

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

# Condition supplémentaire: Envoyer un broadcast au player qui sont sur la tile pour voir si ils peuvent évoluer et si oui alors incantation
# Crypter les messages de broadcast pour chaque team
# Fork et se connecter avec un process enfant
