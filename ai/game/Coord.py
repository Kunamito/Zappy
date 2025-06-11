##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## Coord
##

class Coord():
    def __init__(self, x : int = 0, y : int = 0):
        self.x = 0
        self.y = 0

    def __add__(self, other):
        self.x + other.x
        self.y + other.y

    def __mod__(self, other):
        self.x % other.x
        self.y % other.y

    def __eq__(self, other):
        return self.x == other.x and self.y == other.y

    def __hash__(self):
        return hash((self.x, self.y))
