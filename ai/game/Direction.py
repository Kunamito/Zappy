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

DIRECTION_NUMBER : list[tuple[int, str]] = [
    [0, ""],
    [1, "Forward\n"],
    [2, "Left\nForward\nRight\nForward\n"],
    [3, "Left\nForward\nRight\n"],
    [4, "Left\nForward\nLeft\nForward\n"],
    [5, "Left\nLeft\nForward\n"],
    [6, "Right\nForward\nRight\nForward\n"],
    [7, "Right\nForward\n"],
    [8, "Right\nForward\nLeft\nForward\n"]
]
