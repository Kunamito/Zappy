##
## EPITECH PROJECT, 2025
## B-_yEP-400-PAR-4-1-_zapp_y-abel.daverio
## File description:
## Vector
##

class Graph :
    def __init__(self, size) -> None:
        self.adj_matrix = [[0] * size for _ in range(size)]
        self.size : int = size
        self.vertex_data = [''] * size

    def add_edge(self, u, v, weight) -> None:
        if 0 <= u < self.size and 0 <= v < self.size:
            self.adj_matrix[u][v] = weight
            self.adj_matrix[v][u] = weight

    def add_vertex_data(self, vertex : int, data : str) -> None:
        if 0 <= vertex < self.size:
            self.vertex_data[vertex] = data
