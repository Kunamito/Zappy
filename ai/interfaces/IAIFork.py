##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## IAIFork
##

from abc import ABC, abstractmethod

class IAIFork(ABC):
    @property
    @abstractmethod
    def canFork(self) -> bool:
        pass

    @canFork.setter
    @abstractmethod
    def canFork(self, value: bool):
        pass
