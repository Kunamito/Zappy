##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## IAI
##

from abc import ABC, abstractmethod
from game.State import AIState

class IAIState(ABC):
    @property
    @abstractmethod
    def currentState(self) -> AIState:
        pass

    @currentState.setter
    @abstractmethod
    def currentState(self, value: AIState):
        pass

    @property
    @abstractmethod
    def previousState(self) -> AIState:
        pass

    @previousState.setter
    @abstractmethod
    def previousState(self, value: AIState):
        pass
