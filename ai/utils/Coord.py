##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## Coord
##

class Coord():
    def __init__(self, x: int = 0, y: int = 0) -> None:
        self._x = x
        self._y = y

    @property
    def x(self) -> int:
        return self._x

    @x.setter
    def x(self, value: int) -> None:
        self._x = value

    @property
    def y(self) -> int:
        return self._y

    @y.setter
    def y(self, value: int) -> None:
        self._y = value

    def __add__(self, other: "Coord") -> "Coord":
        return Coord(self._x + other._x, self._y + other._y)

    def __mod__(self, other: "Coord") -> "Coord":
        return Coord(self._x % other._x, self._y % other._y)

    def __eq__(self, other: object) -> bool:
        if (self is None or other is None):
            return self is None and other is None
        return self._x == other._x and self._y == other._y

    def __hash__(self) -> int:
        return hash((self._x, self._y))
