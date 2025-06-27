##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## IAI
##

from abc import ABC, abstractmethod

class IAIElevation(ABC):
    @property
    @abstractmethod
    def launchElevation(self) -> bool:
        pass

    @launchElevation.setter
    @abstractmethod
    def launchElevation(self, value: bool):
        pass

    @property
    @abstractmethod
    def connectNbr(self) -> int:
        pass

    @connectNbr.setter
    @abstractmethod
    def connectNbr(self, value: int):
        pass
