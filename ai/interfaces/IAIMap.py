##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## IAI
##

from abc import ABC, abstractmethod
from game.Map import Map

class IAIMap(ABC):
    @property
    @abstractmethod
    def map(self) -> Map:
        pass

    @map.setter
    @abstractmethod
    def map(self, value: Map):
        pass
