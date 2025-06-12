##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## handleResponse
##

from game.Direction import Direction
from game.Elevation import Resource
from game.Coord import Coord
from interfaces.IAI import IAI

class AIResponseHandler():
    @staticmethod
    def updateInventory(ai : IAI, respond : str) -> None:
        stones : list[str] = respond[1:-1].split(", ")
        for elem in stones:
            items : list[str] = elem.split(" ")
            ai.inventory[items[0]] += int(items[1])

    @staticmethod
    def __getVisionCoord(ai : IAI) -> list[Coord]:
        vision : list[Coord] = []
        dx, dy = ai.direction.value
        for unit in range(ai.level + 1):
            for side in range(-unit, unit + 1):
                pos : Coord = Coord()
                if (ai.direction == Direction.UP or ai.direction == Direction.DOWN):
                    pos.x = (ai.position.x + side) % ai.mapSize.x
                    pos.y = (ai.position.y + unit * dy) % ai.mapSize.y
                else:
                    pos.x = (ai.position.x + unit * dx) % ai.mapSize.x
                    pos.y = (ai.position.y + side) % ai.mapSize.y
                vision.append(pos)
        return vision

    @staticmethod
    def updateTiles(ai : IAI, respond : str) -> None:
        elements : list[str] = respond[1:-1].split(",")
        vision : list[Coord] = AIResponseHandler.__getVisionCoord()
        for pos, tile in zip(vision, elements):
            resources : dict[Resource, int] = {}
            for item in tile.strip().split():
                resources[Resource(item)] += 1
            ai.map.updateTiles(pos, resources)

    @staticmethod
    def moveForward(ai : IAI, respond : str) -> None:
        if (ai.direction == Direction.UP or ai.direction == Direction.DOWN):
            ai.position.y = (ai.position.y + ai.direction.y) % ai.mapSize.y
        else:
            ai.position.x = (ai.position.x + ai.direction.x) % ai.mapSize.x

    @staticmethod
    def turnRight(ai : IAI, respond : str) -> None:
        directions : list[Direction] = list(Direction)
        for index, dir in enumerate(directions, 1):
            if (dir == ai.direction):
                ai.direction = directions[((index + 1) % len(directions)) - 1]

    @staticmethod
    def turnLeft(ai : IAI, respond : str) -> None:
        directions : list[Direction] = list(Direction)
        for index, dir in enumerate(directions, 1):
            if (dir == ai.direction):
                ai.direction = directions[((index - 1) % len(directions)) - 1]

    @staticmethod
    def broadcast(ai : IAI, respond : str) -> None:
        pass

    @staticmethod
    def getConnectNbr(ai : IAI, respond : str) -> None:
        ai.connectNbr = int(respond)

    @staticmethod
    def fork(ai : IAI, respond : str) -> None:
        pass

    @staticmethod
    def ejectPlayer(ai : IAI, respond : str) -> None:
        if respond == "ko":
            return
        pass

    @staticmethod
    def takeObject(ai : IAI, respond : str) -> None:
        if respond == "ko":
            return
        object : Resource = Resource(respond.split()[1])
        ai.inventory[object] += 1

    @staticmethod
    def setObjectDown(ai : IAI, respond : str) -> None:
        if respond == "ko":
            return
        object : Resource = Resource(respond.split()[1])
        ai.inventory[object] -= 1

    @staticmethod
    def makeIncantation(ai : IAI, respond : str) -> None:
        if respond == "ko":
            return
        ai.level += 1
