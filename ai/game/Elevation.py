##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## Elevation
##

from game.Resource import Resource


class ElevationInfo:
    def __init__(
        self,
        elevation: int,
        nbPlayer: int,
        linemate: int,
        deraumere: int,
        sibur: int,
        mendiane: int,
        phiras: int,
        thystame: int,
        wantedFood: int,
    ) -> None:
        self.elevation = elevation
        self.nbPlayer = nbPlayer
        self.linemate = linemate
        self.deraumere = deraumere
        self.sibur = sibur
        self.mendiane = mendiane
        self.phiras = phiras
        self.thystame = thystame
        self.wantedFood = wantedFood

    def getInfo(self) -> dict[Resource, int]:
        return {
            Resource.LINEMATE: self.linemate,
            Resource.DERAUMERE: self.deraumere,
            Resource.SIBUR: self.sibur,
            Resource.MENDIANE: self.mendiane,
            Resource.PHIRAS: self.phiras,
            Resource.THYSTAME: self.thystame
        }


ELEVATION_TABLE: list[ElevationInfo] = [
    ElevationInfo(2, 1, 1, 0, 0, 0, 0, 0, 10),
    ElevationInfo(3, 2, 1, 1, 1, 0, 0, 0, 15),
    ElevationInfo(4, 2, 2, 0, 1, 0, 2, 0, 20),
    ElevationInfo(5, 4, 1, 1, 2, 0, 1, 0, 20),
    ElevationInfo(6, 4, 1, 2, 1, 3, 0, 0, 25),
    ElevationInfo(7, 6, 1, 2, 3, 0, 1, 0, 30),
    ElevationInfo(8, 6, 2, 2, 2, 2, 2, 1, 30),
]
