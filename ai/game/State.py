##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## State
##

from enum import Enum

class AIState(Enum):
    SEARCH_FOOD = 0
    SEARCH_STONES = 1
    ELEVATION = 2
    FOLLOW_ELEVATION = 3
    SUICIDE = 4
    FORK = 5
    INACTIVE = 6
