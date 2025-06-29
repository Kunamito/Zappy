##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## BroadcastFollower
##

from interfaces.IAICore import IAICore
from interfaces.IAIMap import IAIMap
from game.Direction import Direction, SOUND_DIRECTION_OFFSETS
from utils.Coord import Coord
from game.Map import TileInfo
from game.Elevation import Resource

class IAI(IAICore, IAIMap):
    pass

class BroadcastFollower():
    def __init__(self, ai: IAI):
        self._ai = ai
        self._direction : int = None
        self._wait : bool = True
        self._target: Coord = None
        self._maxStep : int = 1

    @property
    def target(self) -> Coord:
        return self._target

    @target.setter
    def target(self, value: Coord) -> None:
        self._target = value

    @property
    def wait(self) -> bool:
        return self._wait

    @wait.setter
    def wait(self, value: bool) -> None:
        self._wait = value
    
    @property
    def direction(self) -> int:
        return self._direction

    @direction.setter
    def direction(self, value: int) -> None:
        self._direction = value

    def setDirection(self, direction: int) -> None:
        self._direction = direction
        self._wait = False

    def reset(self) -> None:
        self._target = None
        self._wait = True
    
    def isArrive(self) -> bool:
        if self._direction is None:
            return False
        return (self._direction == 0)

    def computeTarget(self) -> None:
        if (self._direction is None):
            return
        if self._direction == 0:
            self._target = self._ai.position
            return

        directions : list[Direction] = list(Direction)
        rotation : int = directions.index(self._ai.direction)
        offset = SOUND_DIRECTION_OFFSETS[self._direction]
        x, y = offset.x, offset.y

        for _ in range(rotation):
            x, y = y, -x
        rotatedOffset : Coord = Coord(x, y)
        self._target = Coord(
            (self._ai.position.x + rotatedOffset.x * self._maxStep) % self._ai.map.width,
            (self._ai.position.y + rotatedOffset.y * self._maxStep) % self._ai.map.height
        )

    def getActions(self) -> str:
        if self._target is None:
            return "Look\nInventory\n"

        if self._ai.position == self._target:
            self.reset()
            return "Look\nInventory\n"

        # currentTile : TileInfo = self._ai.map.tiles[self._ai.position]
        # if currentTile.resources[Resource.PLAYER] > 1:
        #     self.reset()
        #     return "Look\nInventory\n"

        nextDir : Direction = self.__getDirection(self._ai.position, self._target)
        if nextDir != self._ai.direction:
            return self.__turnTowards(nextDir)
        return "Forward\n"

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

    def __getDirection(self, src: Coord, dst: Coord) -> Direction:
        if src.x < dst.x:
            return Direction.RIGHT
        elif src.x > dst.x:
            return Direction.LEFT
        elif src.y < dst.y:
            return Direction.DOWN
        elif src.y > dst.y:
            return Direction.UP
        return self._ai.direction
