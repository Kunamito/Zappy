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
from interfaces.IAI import IAI

def isResponseInventory(response : list[str]):
    for word in response:
        splitsResponse : list[str] = word.split(' ')
        if splitsResponse == [""]:
            return False
        print(splitsResponse[1][0].isnumeric())
        return(splitsResponse[1][0].isnumeric())


class AIResponseHandler:
    @staticmethod
    def updateInventory(ai: IAI, respond: str) -> None:
        print(f"RESPONSE = {respond}")
        stones: list[str] = respond[1:-1].split(", ")
        print(isResponseInventory(stones))
        if stones == [""] or isResponseInventory(stones) == False:
            return
        print("this is a inventory", stones)
        for elem in stones:
            print("caca", elem)
            items: list[str] = elem.split(" ")
            ai.inventory[Resource(items[0])] = int(items[1])
            print("i printed : ", items[0], ai.inventory[Resource(items[0])])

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
    def updateTiles(ai: IAI, respond: str) -> None:
        elements: list[str] = respond[1:-1].split(",")
        print("this is not a inventory")
        if elements == [""]:
            return
        if isResponseInventory(elements) == True:
            return
        vision: list[Coord] = AIResponseHandler.__getVisionCoord(ai)
        print("list index error is not here")
        for pos, tile in zip(vision, elements):
            resources: dict[Resource, int] = defaultdict(int)
            for item in tile.strip().split():
                resources[Resource(item)] += 1
            ai.map.updateTiles(pos, resources)
            print("sheesh")

    @staticmethod
    def moveForward(ai: IAI, respond: str) -> None:
        dirCoord: Coord = ai.direction.value
        if ai.direction == Direction.UP or ai.direction == Direction.DOWN:
            ai.position.y = (ai.position.y + dirCoord.y) % ai.mapSize.y
        else:
            ai.position.x = (ai.position.x + dirCoord.x) % ai.mapSize.x

    @staticmethod
    def turnRight(ai: IAI, respond: str) -> None:
        directions: list[Direction] = list(Direction)
        for index, dir in enumerate(directions, 1):
            if dir == ai.direction:
                ai.direction = directions[((index + 1) % len(directions)) - 1]

    @staticmethod
    def turnLeft(ai: IAI, respond: str) -> None:
        directions: list[Direction] = list(Direction)
        for index, dir in enumerate(directions, 1):
            if dir == ai.direction:
                ai.direction = directions[((index - 1) % len(directions)) - 1]

    @staticmethod
    def broadcast(ai: IAI, respond: str) -> None:
        pass

    @staticmethod
    def getConnectNbr(ai: IAI, respond: str) -> None:
        ai.connectNbr = int(respond)

    @staticmethod
    def fork(ai: IAI, respond: str) -> None:
        pass

    @staticmethod
    def ejectPlayer(ai: IAI, respond: str) -> None:
        if respond == "ko":
            return
        pass

    @staticmethod
    def takeObject(ai: IAI, respond: str) -> None:
        if respond == "ko":
            return
        object: Resource = Resource(respond.split()[1])
        ai.inventory[object] += 1

    @staticmethod
    def setObjectDown(ai: IAI, respond: str) -> None:
        if respond == "ko":
            return
        object: Resource = Resource(respond.split()[1])
        ai.inventory[object] -= 1

    @staticmethod
    def makeIncantation(ai: IAI, respond: str) -> None:
        if respond == "ko":
            return
        ai.level += 1
