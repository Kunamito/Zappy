##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## IAI
##

from abc import ABC, abstractmethod
from utils.BroadcastFollower import BroadcastFollower

class IAIBroadcast(ABC):
    @property
    @abstractmethod
    def follower(self) -> BroadcastFollower:
        pass

    @follower.setter
    @abstractmethod
    def follower(self, value: BroadcastFollower):
        pass
