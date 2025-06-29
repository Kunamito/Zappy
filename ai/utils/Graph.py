##
## EPITECH PROJECT, 2025
## B-_yEP-400-PAR-4-1-_zapp_y-abel.daverio
## File description:
## Vector
##

from game.Map import Map
from utils.Coord import Coord
from game.Elevation import ELEVATION_TABLE, Resource

class Graph :
    def __init__(self, size : int) -> None:
        self.adj_matrix = [[0.0] * size for _ in range(size)]
        self.size : int = size
        self.vertex_data = [[""]] * size

    def add_edge(self, u : int, v : int, weight: float) -> None:
        if 0 <= u < self.size and 0 <= v < self.size:
            self.adj_matrix[u][v] = weight
            self.adj_matrix[v][u] = weight

    def add_vertex_data(self, vertex : int, data : list[str]) -> None:
        if 0 <= vertex < self.size:
            self.vertex_data[vertex] = data

    def unpackData(self, ressources : dict[Resource, int]) -> list[str]:
        count : int = 0
        index : int = 0
        valueStr : list[str] = [""]
        for data in Resource:
            currentNumber : int = ressources[Resource(count)]
            valueStr[index] = "/".join([str(data), str(currentNumber)])
            index += 1
            count += 1
        return valueStr

    def create_Graph(self, map: Map, vision : list[Coord]):
        self.size = len(vision)
        for coordinates in vision:
            index : int = 0
            self.add_vertex_data(index, self.unpackData(map._tiles[coordinates]._resources))
            index += 1
        multiplier : int = 2
        base : int = 2
        index : int = 0
        for coordinates in vision:
            if (index == 0):
                self.add_edge(0, 0 + multiplier, map._tiles[coordinates].trust)
                index += 1
                continue
            for place in range(int(base / multiplier)):
                coordinates._x -= place
                self.add_edge(base - place, int(base - (place + 1)), map._tiles[coordinates].trust)
            for place in range(int(base / multiplier)):
                coordinates._x += place
                self.add_edge(base + place, int(base + (place + 1)), map._tiles[coordinates].trust)
            base += 2 + 2 * index
