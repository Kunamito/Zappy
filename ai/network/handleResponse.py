##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## handleResponse
##

from collections import defaultdict

from game.Direction import Direction
from game.Elevation import Resource
from utils.Coord import Coord
from interfaces.IAICore import IAICore
from interfaces.IAIMap import IAIMap
from interfaces.IAIElevation import IAIElevation
from interfaces.IAIInventory import IAIInventory
from game.State import AIState
from interfaces.IAIState import IAIState

class IAI(IAICore, IAIMap, IAIElevation, IAIInventory, IAIState):
    pass

class AIResponseHandler:
    @staticmethod
    def updateInventory(ai: IAI, respond: str, request : str) -> None:
        stones: list[str] = [stone.strip() for stone in respond[1:-1].split(",")]
        for elem in stones:
            items: list[str] = elem.split(" ")
            if (len(items) < 2):
                return
            ai.inventory[Resource(items[0])] = int(items[1])

    @staticmethod
    def __getVisionCoord(ai: IAI) -> list[Coord]:
        vision: list[Coord] = []
        dirCoord: Coord = ai.direction.value
        for unit in range(ai.level + 1):
            for side in range(-unit, unit + 1):
                pos: Coord = Coord()
                if ai.direction == Direction.UP or ai.direction == Direction.DOWN:
                    pos.x = (ai.position.x + side) % ai.mapSize.x
                    pos.y = (ai.position.y + unit * dirCoord.y) % ai.mapSize.y
                else:
                    pos.x = (ai.position.x + unit * dirCoord.x) % ai.mapSize.x
                    pos.y = (ai.position.y + side) % ai.mapSize.y
                vision.append(pos)
        return vision

    @staticmethod
    def updateTiles(ai: IAI, respond: str, request : str) -> None:
        elements: list[str] = [elem.strip() for elem in respond[1:-1].split(",")]
        vision: list[Coord] = AIResponseHandler.__getVisionCoord(ai)
        for pos, tile in zip(vision, elements):
            resources: dict[Resource, int] = defaultdict(int)
            for item in tile.strip().split():
                try:
                    resources[Resource(item)] += 1
                except ValueError:
                    return
            ai.map.updateTiles(pos, resources)

    @staticmethod
    def moveForward(ai: IAI, respond: str, request : str) -> None:
        dirCoord: Coord = ai.direction.value
        ai.map.tiles[ai.position].resources[Resource.PLAYER] -= 1
        if ai.direction == Direction.UP or ai.direction == Direction.DOWN:
            ai.position.y = (ai.position.y + dirCoord.y) % ai.mapSize.y
        else:
            ai.position.x = (ai.position.x + dirCoord.x) % ai.mapSize.x
        ai.map.tiles[ai.position].resources[Resource.PLAYER] += 1

    @staticmethod
    def turnRight(ai: IAI, respond: str, request : str) -> None:
        directions: list[Direction] = list(Direction)
        current_index = directions.index(ai.direction)
        ai.direction = directions[(current_index + 1) % len(directions)]

    @staticmethod
    def turnLeft(ai: IAI, respond: str, request : str) -> None:
        directions: list[Direction] = list(Direction)
        current_index = directions.index(ai.direction)
        ai.direction = directions[(current_index - 1) % len(directions)]

    @staticmethod
    def broadcast(ai: IAI, respond: str, request : str) -> None:
        pass

    @staticmethod
    def getConnectNbr(ai: IAI, respond: str, request : str) -> None:
        ai.connectNbr = int(respond)

    @staticmethod
    def fork(ai: IAI, respond: str, request : str) -> None:
        pass

    @staticmethod
    def ejectPlayer(ai: IAI, respond: str, request : str) -> None:
        if respond == "ko":
            return
        pass

    @staticmethod
    def takeObject(ai: IAI, respond: str, request : str) -> None:
        object: Resource = Resource(request.split()[1])

        if respond == "ko":
            if ai.map.tiles[ai.position].resources[object] > 0:
                ai.map.tiles[ai.position].resources[object] -= 1
            return
        ai.inventory[object] += 1
        ai.map.tiles[ai.position].resources[object] -= 1

    @staticmethod
    def setObjectDown(ai: IAI, respond: str, request : str) -> None:
        if respond == "ko":
            return
        object: Resource = Resource(request.split()[1])
        ai.inventory[object] -= 1
        ai.map.tiles[ai.position].resources[object] += 1

    @staticmethod
    def makeIncantation(ai: IAI, respond: str, request : str) -> None:
        ai.launchElevation = False
        if respond == "ko":
            return
        ai.level += 1
        print("AI - Elevation: {} -> {}".format(ai.level - 1, ai.level))
        ai.logger.debug("AI - Elevation: %d -> %d", ai.level - 1, ai.level)
