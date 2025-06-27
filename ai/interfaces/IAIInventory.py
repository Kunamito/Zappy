##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## IAI
##

from abc import ABC, abstractmethod
from game.Elevation import Resource

class IAIInventory(ABC):
    @property
    @abstractmethod
    def inventory(self) -> dict[Resource, int]:
        pass

    @inventory.setter
    @abstractmethod
    def inventory(self, value: dict[Resource, int]):
        pass
