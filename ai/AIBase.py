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
from collections import defaultdict

from interfaces.IAI import IAI
from AIInit import AIInit
from game.Elevation import ELEVATION_TABLE, Resource
from game.Map import Map
from utils.Coord import Coord
from network.Protocol import PROTOCOL_TABLE
from game.Direction import Direction

class AIState(Enum):
    SEARCH_FOOD = 0
    SEARCH_STONES = 1
    ELEVATION = 2
    INACTIVE = 3

class AIBase(AIInit, IAI):
    def __init__(self, network : NetworkManager, teamName : str, logger : logging.Logger = None) -> None:
        super().__init__(network, teamName, logger)

        self._currentState = AIState.SEARCH_FOOD
        self._previousState = None

        self._level: int = 1
        self._inventory: dict[Resource, int] = defaultdict(int)

        self._position: Coord = Coord()
        self._pastStone : Coord = Coord(0, 0)
        self._pastFood : Coord = Coord(0, 0)
        self._direction: Direction = random.choice(list(Direction))
        self._map: Map = None

        self._connectNbr: int = None

        self.run()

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

    def __handleRequest(self) -> None:
        while (not self.respondQueue.empty()):
            response : str = self.respondQueue.get()
            if response.startswith("message"):
                continue
            if response.startswith("dead"):
                self.stopProcess = True
                self.currentState = AIState.INACTIVE
                return

            request : str = self.requestQueue.get()

            for command, action in PROTOCOL_TABLE.items():
                if (request.split()[0] is command):
                    self.logger.debug("AI - handle command: %s", command)
                    action(self, response)
            if self._previousState is not None:
                self._currentState = self._previousState
                self._previousState = None

    def __getCloserPositionStone(self) -> Coord:
        for currentPos in self.__getVisionCoord():
            count : int = 0
            for data in Resource:
                currentStone = self._map._tiles[currentPos]._resources[Resource(count)]
                if currentStone > 0 and data != "food" and data != "player":
                    return currentPos
        return Coord(0, 0)

    def __getCloserPositionFood(self) -> Coord:
        for currentPos in self.__getVisionCoord():
            count : int = 0
            print(self._map._tiles[currentPos]._resources)
            for data in Resource:
                currentFood = self._map._tiles[currentPos]._resources[Resource(data)]
                if data == Resource.FOOD and currentFood > 0:
                    print(self._map._tiles[currentPos]._resources)
                if data == Resource.FOOD and currentFood > 0:
                    print("passé return")
                    return currentPos
                count += 1
        return Coord(0, 0)

    def __handleState(self) -> None:
        if self._currentState == AIState.SEARCH_FOOD:

            self.__handleSearchFood()
        elif self._currentState == AIState.SEARCH_STONES:
            self.__handleSearchStones()
        elif self._currentState == AIState.ELEVATION:
            self.__handleElevation()
        elif self._currentState == AIState.INACTIVE:
            pass

    def _start(self) -> None:
        try:
            self._map = Map(self.mapSize.x,self.mapSize.y)
            while (not self.stopProcess):
                self.__handleRequest()
                self.__handleSetState()
                self.__handleState()
                self._sendCommand()
        except ServerDisconnectedError:
            print("Server close connection.")
        except NetworkError as e:
            print("Network error :", e)
        except Exception as e:
            print("Error occurred:", e)

    def __getVisionCoord(self) -> list[Coord]:
        vision : list[Coord] = []
        dirCoord = self._direction.value
        for unit in range(self._level + 1):
            for side in range(-unit, unit + 1):
                pos : Coord = Coord()
                if (self._direction == Direction.UP or self._direction == Direction.DOWN):
                    pos.x = (self._position.x + side) % self.mapSize.x
                    pos.y = (self._position.y + unit * dirCoord.y) % self.map.height
                else:
                    pos.x = (self._position.x + unit * dirCoord.x) % self.map.width
                    pos.y = (self._position.y + side) % self.mapSize.y
                vision.append(pos)
        return vision

    def __handleSetState(self) -> None:
        self.network.addToSendQueue("Look\n")
        if self.inventory["food"] < 2:
            self._previousState = self._currentState
            self._currentState = AIState.SEARCH_FOOD
            return
        print("prout")
        if not self.__checkElevation():
            self._previousState = self._currentState
            self._currentState = AIState.SEARCH_STONES
            return
        else:
            self._previousState = self._currentState
            self._currentState = AIState.ELEVATION
            return

    def __handleSearchFood(self) -> None:
        posFood : Coord = self._pastFood
        if posFood == Coord(0, 0):
            posFood = self.__getCloserPositionFood()
        if posFood == Coord(0, 0):
            if self.position == posFood:
                self.network.addToSendQueue("Take\n")
                print("yes yes yes ice scream so good")
            self._previousState = self._currentState
            self._currentState = AIState.INACTIVE
            self.network.addToSendQueue("Forward\n")
            return
        if self._position._y > posFood._y:
            self.network.addToSendQueue("Right\n")
            self.network.addToSendQueue("Forward\n")
            self.network.addToSendQueue("Left\n")
            return
        if self._position._y < posFood._y:
            self.network.addToSendQueue("Left\n")
            self.network.addToSendQueue("Forward\n")
            self.network.addToSendQueue("Right\n")
            return
        if self._position._y == posFood._y and self._position._x != posFood._x:
            self.network.addToSendQueue("Forward\n")#aller tout droit
            return
        print("take food")
        #Checher les pierres requises les plus proches en fonction de l'indice de confiance et de la position des joueurs


    def __handleSearchStones(self) -> None:
        posStone : Coord = self._pastStone
        if posStone == Coord(0, 0):
            posStone = self.__getCloserPositionStone()
        if posStone == Coord(0, 0):
            self._previousState = self._currentState
            self._currentState = AIState.INACTIVE
            self.network.addToSendQueue("Forward\n")
            return
        if self._position._x > posStone._x:
            # aller a droite
            pass
        if self._position._x < posStone._x:
            #aller a gauche
            pass
        #aller tout droit
        #Checher les pierres requises les plus proches en fonction de l'indice de confiance et de la position des joueurs

    def __handleElevation(self) -> None:
        #BroadCast des message au autre IA  pour venir à sa position en boucle jusqu'à qu'il y ai les bonnes conditions (bon nombre de personne)
        self._previousState = self._currentState
        self._currentState = AIState.INACTIVE
        self.network.addToSendQueue("Forward\n")

    def __checkElevation(self) -> bool:
        for index, elevation in enumerate(ELEVATION_TABLE):
            elevInfo : dict[Resource, int] = elevation.getInfo()
            if (elevation.elevation == self._level + 1):
                for stone, quantity in elevInfo.items():
                    if (quantity <= 0):
                        continue
                    if (stone not in self._inventory or self._inventory[stone] < quantity):
                        return False
            if (len(ELEVATION_TABLE) is index - 1):
                return False
        return True
