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

# DIRECTION_NUMBER: dict[int, str] = {
#     0: "",
#     1: "Forward\n",
#     2: "Forward\nLeft\nForward\nRight\n",
#     3: "Left\nForward\nRight\n",
#     4: "Left\nForward\nLeft\nForward\n",
#     5: "Left\nLeft\nForward\n",
#     6: "Right\nForward\nRight\nForward\n",
#     7: "Right\nForward\nLeft\n",
#     8: "Forward\nRight\nForward\nLeft\n"
# }

SOUND_DIRECTION_OFFSETS = {
    0: Coord(0, 0),
    1: Coord(0, -1),
    2: Coord(-1, -1),
    3: Coord(-1, 0),
    4: Coord(-1, 1),
    5: Coord(0, 1),
    6: Coord(1, 1),
    7: Coord(1, 0),
    8: Coord(1, -1),
}
