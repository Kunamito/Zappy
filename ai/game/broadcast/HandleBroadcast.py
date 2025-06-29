##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## HandleBroadcast
##

from interfaces.IAICore import IAICore
from interfaces.IAIBroadcast import IAIBroadcast
from interfaces.IAIState import IAIState
from interfaces.IAIFork import IAIFork
from game.State import AIState
from utils.BroadcastFollower import BroadcastFollower

class IAI(IAICore, IAIBroadcast, IAIState, IAIFork):
    pass

class BroadcastMessageHandler():

    @staticmethod
    def elevationInProgress(ai: IAI, message: str, direction : int) -> None:
        otherId = message.split(":")[0]
        level = int(message.split(":")[2])

        if level != ai.level:
            return
        if (ai.previousState is not AIState.SEARCH_FOOD):
            if (ai.previousState is AIState.ELEVATION and ai.clientId > otherId):
                ai.follower = BroadcastFollower(ai)
                return
            if ai.follower.wait:
                ai.follower.setDirection(direction)
                ai.follower.computeTarget()

    @staticmethod
    def elevationCancel(ai: IAI, message: str,  direction : int) -> None:
        level = int(message.split(":")[2])
        if level == ai.level:
            ai.follower = BroadcastFollower(ai)

    @staticmethod
    def elevationStarting(ai: IAI, message: str,  direction : int) -> None:
        level = int(message.split(":")[2])
        if level == ai.level:
            if (ai.follower.isArrive() == False):
                ai.follower = BroadcastFollower(ai)

    @staticmethod
    def forked(ai: IAI, message: str,  direction : int) -> None:
        ai.canFork = False
