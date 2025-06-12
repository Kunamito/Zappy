##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## Elevation
##

from enum import Enum

class Resource(Enum):
    PLAYER = "player"
    FOOD = "food"
    LINEMATE = "linemate"
    DERAUMERE = "deraumere"
    SIBUR = "sibur"
    MENDIANE = "mendiane"
    PHIRAS = "phiras"
    THYSTAME = "thystame"

class ElevationInfo():
    def __init__(
        self, elevation : int,
        nbPlayer : int,
        linemate : int,
        deraumere : int,
        sibur : int,
        mendiane : int,
        phiras : int,
        thystame : int
    ) -> None:
        self._elevation = elevation
        self._nbPlayer = nbPlayer
        self._linemate = linemate
        self._deraumere = deraumere
        self._sibur = sibur
        self._mendiane = mendiane
        self._phiras = phiras
        self._thystame = thystame

    @property
    def elevation(self) -> int:
        return self._elevation

    @property
    def nbPlayer(self) -> int:
        return self._nbPlayer

    def getInfo(self) -> dict[Resource, int]:
        return {
            Resource.LINEMATE: self._linemate,
            Resource.DERAUMERE: self._deraumere,
            Resource.SIBUR: self._sibur,
            Resource.MENDIANE: self._mendiane,
            Resource.PHIRAS: self._phiras,
            Resource.THYSTAME: self._thystame
        }

ELEVATION_TABLE : list[ElevationInfo] = [
    ElevationInfo(2, 1, 1, 0, 0, 0, 0, 0),
    ElevationInfo(3, 2, 1, 1, 1, 0, 0, 0),
    ElevationInfo(4, 2, 2, 0, 1, 0, 2, 0),
    ElevationInfo(5, 4, 1, 1, 2, 0, 1, 0),
    ElevationInfo(6, 4, 1, 2, 1, 3, 0, 0),
    ElevationInfo(7, 6, 1, 2, 3, 0, 1, 0),
    ElevationInfo(8, 6, 2, 2, 2, 2, 2, 1)
]
