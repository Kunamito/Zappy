##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## ResourceFinder
##

from interfaces.IAI import IAI
from game.Elevation import Resource
from utils.Coord import Coord
from game.Direction import Direction
from collections import deque
from game.Map import TileInfo

class ResourceFinder():
    def __init__(self, ai: IAI, targets: list[Resource]):
        self._ai = ai
        self._targets : list[Resource] = targets
        self._currentTarget : Coord = None
        self._targetCounter : int = 0
        self._recentTiles : deque[Coord] = deque(maxlen=3)

    @property
    def ai(self) -> IAI:
        return self._ai

    @ai.setter
    def ai(self, value: IAI) -> None:
        self._ai = value

    @property
    def targets(self) -> list[Resource]:
        return self._targets

    @targets.setter
    def targets(self, value: list[Resource]) -> None:
        self._targets = value

    @property
    def currentTarget(self) -> Coord:
        return self._currentTarget

    @currentTarget.setter
    def currentTarget(self, value: Coord) -> None:
        self._currentTarget = value

    @property
    def targetCounter(self) -> int:
        return self._targetCounter

    @targetCounter.setter
    def targetCounter(self, value: int) -> None:
        self._targetCounter = value

    @property
    def recentTiles(self) -> deque[Coord]:
        return self._recentTiles

    @recentTiles.setter
    def recentTiles(self, value: deque[Coord]) -> None:
        self._recentTiles = value
    
    def reset(self):
        self._currentTarget : Coord = None
        self._targetCounter : int = 0
        self._recentTiles : deque[Coord] = deque(maxlen=3)

    def updateResource(self, targets: list[Resource]) -> None:
        self._targets = targets

    def findBestTile(self) -> Coord:
        # if self._currentTarget is not None:
        #     if self._targetCounter < 5:
        #         self._targetCounter += 1
        #         return self._currentTarget
        #     else:
        #         self._currentTarget = None
        if self._ai.position == self._currentTarget:
            self._currentTarget = None

        if self._currentTarget is not None:
            return self._currentTarget

        best_score : float = 0
        best_tile : Coord = None

        for coord, tile in self._ai.map.tiles.items():
            if coord in self._recentTiles:
                continue
            total_score = 0
            for res in self._targets:
                quantity = tile.resources[res]
                if quantity == 0:
                    continue
                distance = abs(self._ai.position.x - coord.x) + abs(self._ai.position.y - coord.y)
                if distance == 0:
                    distance = 0.1
                total_score += (tile.trust * quantity) / distance
            if total_score > best_score + 0.1:
                best_score = total_score
                best_tile = coord

        if best_tile is None:
            self._recentTiles.clear()
            return best_tile

        self._currentTarget = best_tile
        # self._targetCounter = 0
        self._recentTiles.append(best_tile)
        return best_tile

    # def getAction(self, targetCoord : Coord) -> str:
    #     tile : TileInfo = self._ai.map.tiles[self._ai.position]
    #     actions : str = ""
    #     if tile is not None:
    #         for res in self._targets  + [Resource.FOOD]:
    #             if tile.resources[res] > 0:
    #                 actions += "Take {}\n".format(res.value)
    #         if len(actions) > 0:
    #             return actions

    #     if (self._ai.position == targetCoord):
    #         return "Forward\n"

    #     nextDir : Direction = self.__getDirection(self._ai.position, targetCoord)
    #     if nextDir != self._ai.direction:
    #         return self.__turnTowards(nextDir)
    #     return "Forward\n"

    def __turnTowards(self, wanted: Direction) -> str:
        directions : list[Direction] = list(Direction)
        current : int = directions.index(self._ai.direction)
        target : int = directions.index(wanted)

        if (target - current) % len(directions) == 1:
            return "Right\n"
        elif (current - target) % len(directions) == 1:
            return "Left\n"
        else:
            return "Right\nRight\n"

    # def __getDirection(self, src: Coord, dst: Coord) -> Direction:
    #     if src.y < dst.y:
    #         return Direction.DOWN
    #     elif src.y > dst.y:
    #         return Direction.UP
    #     elif src.x < dst.x:
    #         return Direction.RIGHT
    #     else:
    #         return Direction.LEFT

    def getAction(self, targetCoord: Coord) -> str:
        tile : TileInfo = self._ai.map.tiles[self._ai.position]
        actions : str = ""
        for res in self._targets + [Resource.FOOD]:
            print("RESOURCE:", res)
            if tile.resources[res] > 0:
                actions += f"Take {res.value}\n"
        if len(actions) > 0:
            return actions

        if self._ai.position == targetCoord:
            self._currentTarget = None
            return "Look\n"

        dx : int = targetCoord.x - self._ai.position.x
        dy : int = targetCoord.y - self._ai.position.y

        if dx != 0:
            wantedDir : Direction = Direction.RIGHT if dx > 0 else Direction.LEFT
        elif dy != 0:
            wantedDir : Direction = Direction.DOWN if dy > 0 else Direction.UP
        else:
            return "Look\n"

        if wantedDir != self._ai.direction:
            return self.__turnTowards(wantedDir)
        return "Forward\n"
