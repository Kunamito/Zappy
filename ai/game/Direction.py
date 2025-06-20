##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## Direction
##

from enum import Enum
from utils.Coord import Coord


class Direction(Enum):
    UP = Coord(0, -1)
    RIGHT = Coord(1, 0)
    DOWN = Coord(0, 1)
    LEFT = Coord(-1, 0)
