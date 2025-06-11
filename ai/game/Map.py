##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## Map
##

from game.Coord import Coord
from game.Elevation import Resource

class TileInfo():
    def __init__(self, resources : dict[Resource, int] = None, trust : int = None):
        if (resources == None or trust == None):
            self.resources : dict[Resource, int] = {}
            self.trust : int = 0

class Map():
    def __init__(self, width : int, height : int):
        self.width : int = width
        self.height : int = height
        self.tiles : dict[Coord, TileInfo] = {}

    def updateTiles(self, position : Coord, resources : dict[Resource, int]):
        tile : TileInfo = TileInfo(resources, 0)
        self.tiles[position] = tile

    def updateTrust(self, amount=1):
        pass
