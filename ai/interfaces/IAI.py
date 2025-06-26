##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## IAI
##


from abc import ABC, abstractmethod
from game.Elevation import Resource
from utils.Coord import Coord
from game.Map import Map
from game.Direction import Direction


class IAI(ABC):
    @property
    @abstractmethod
    def inventory(self) -> dict[Resource, int]:
        pass

    @inventory.setter
    @abstractmethod
    def inventory(self, value: dict[Resource, int]):
        pass

    @property
    @abstractmethod
    def level(self) -> int:
        pass

    @level.setter
    @abstractmethod
    def level(self, value: int):
        pass

    @property
    @abstractmethod
    def position(self) -> Coord:
        pass

    @position.setter
    @abstractmethod
    def position(self, value: Coord):
        pass

    @property
    @abstractmethod
    def direction(self) -> Direction:
        pass

    @direction.setter
    @abstractmethod
    def direction(self, value: Direction):
        pass

    @property
    @abstractmethod
    def map(self) -> Map:
        pass

    @map.setter
    @abstractmethod
    def map(self, value: Map):
        pass

    @property
    @abstractmethod
    def connectNbr(self) -> int:
        pass

    @connectNbr.setter
    @abstractmethod
    def connectNbr(self, value: int):
        pass
    
    @property
    @abstractmethod
    def launchElevation(self) -> bool:
        pass

    @launchElevation.setter
    @abstractmethod
    def launchElevation(self, value: bool):
        pass
