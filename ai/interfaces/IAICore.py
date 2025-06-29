##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## IAI
##

from abc import ABC, abstractmethod
from utils.Coord import Coord
from game.Map import Map
from game.Direction import Direction


class IAICore(ABC):
    @property
    @abstractmethod
    def clientId(self) -> str:
        pass

    @clientId.setter
    @abstractmethod
    def clientId(self, value: str):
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
