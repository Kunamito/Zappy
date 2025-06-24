##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## Map
##

from utils.Coord import Coord
from game.Elevation import Resource
from collections import defaultdict


class TileInfo:
    def __init__(
        self, resources: dict[Resource, int] = None, trust: float = None
    ) -> None:
        self._resources: dict[Resource, int] = (
            resources if resources is not None else defaultdict(int)
        )
        self._trust: float = trust if trust is not None else 1.0

    def __str__(self) -> str:
        tileStr: str = "Tile:\n"
        for resource, quantity in self._resources.items():
            tileStr += "\t {}: {}\n".format(resource.value, quantity)
        return tileStr

    @property
    def resources(self) -> dict[Resource, int]:
        return self._resources

    @resources.setter
    def resources(self, value: dict[Resource, int]) -> None:
        self._resources = value

    @property
    def trust(self) -> float:
        return self._trust

    @trust.setter
    def trust(self, value: float) -> None:
        self._trust = value


class Map:
    def __init__(self, width: int, height: int) -> None:
        self._width: int = width
        self._height: int = height
        self._tiles: dict[Coord, TileInfo] = defaultdict(TileInfo)

    def __str__(self) -> str:
        mapStr: str = "Map:\n"
        for y in range(self._height):
            for x in range(self._width):
                mapStr += "- Coord: x:{} y:{} \n\t{}\n".format(
                    x, y, self._tiles[Coord(x, y)]
                )
            mapStr += "\n"
        return mapStr

    @property
    def width(self) -> int:
        return self._width

    @property
    def height(self) -> int:
        return self._height

    @property
    def tiles(self) -> dict[Coord, TileInfo]:
        return self._tiles

    def updateTiles(self, position: Coord, resources: dict[Resource, int]) -> None:
        tile: TileInfo = TileInfo(resources, 1.0)
        self._tiles[position] = tile

    def updateTrust(self) -> None:
        for tile in self._tiles.values():
            tile.trust = max(0.0, tile.trust - 0.05)
