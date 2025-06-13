##
## EPITECH PROJECT, 2025
## B-_yEP-400-PAR-4-1-_zapp_y-abel.daverio
## File description:
## Vector
##

from math import sqrt

class Vector:
    def __init__(self, x=0, y=0, z=0) -> None:
        self._x: float = x
        self._y: float = y
        self._z: float = z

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
        
    @property
    def z(self) -> int:
        return self._z

    @z.setter
    def z(self, value: int) -> None:
        self._z = value

    def __eq__(self, b):
        v = Vector(self._x, self._y, self._z)
        if type(b) is Vector:
            if self._x == b._x:
                v._x = b._x
            if self._y == b._y:
                v._y = b._y
            if self._z == b._z:
                v._z = b._z
            return v
        if self._x == b:
            v._x = b
        if self._y == b:
            v._y = b
        if self._z == b:
            v._z = b
        return v

    def __lt__(self, b):
        v = Vector(self._x, self._y, self._z)
        if type(b) is Vector:
            if self._x < b._x:
                v._x = b._x
            if self._y < b._y:
                v._y = b._y
            if self._z < b._z:
                v._z = b._z
            return v
        if self._x < b:
            v._x = b
        if self._y < b:
            v._y = b
        if self._z < b:
            v._z = b
        return v

    def __gt__(self, b):
        v = Vector(self._x, self._y, self._z)
        if type(b) is Vector:
            if self._x > b._x:
                v._x = b._x
            if self._y > b._y:
                v._y = b._y
            if self._z > b._z:
                v._z = b._z
            return
        if self._x > b:
            v._x = b
        if self._y > b:
            v._y = b
        if self._z > b:
            v._z = b
        return v

    def abs(self) -> "Vector":
        return Vector(abs(self._x), abs(self._y), abs(self._z))

    def __str__(self) -> str:
        return f"({self._x:.2f}, {self._y:.2f}, {self._z:.2f})"

    def __add__(self, b):
        if type(b) is Vector:
            return Vector(self._x + b._x, self._y + b._y, self._z + b._z)
        return Vector(self._x + b, self._y + b, self._z + b)

    def __sub__(self, b):
        if type(b) is Vector:
            return Vector(self._x - b._x, self._y - b._y, self._z - b._z)
        return Vector(self._x - b, self._y - b, self._z - b)

    def __floordiv__(self, b):
        if type(b) is Vector:
            return Vector(self._x / b._x, self._y / b._y, self._z / b._z)
        return Vector(self._x / b, self._y / b, self._z / b)

    def __truediv__(self, b):
        if type(b) is Vector:
            return Vector(self._x / b._x, self._y / b._y, self._z / b._z)
        return Vector(self._x / b, self._y / b, self._z / b)

    def __mul__(self, b):
        if type(b) is Vector:
            return Vector(self._x * b._x, self._y * b._y, self._z * b._z)
        return Vector(self._x * b, self._y * b, self._z * b)

def norm(v: Vector):
    return sqrt(pow(v.x, 2) + pow(v.y, 2) + pow(v.z, 2))

def vmax(v: Vector, b):
    return v < b

def vmin(v: Vector, b):
    return v > b

def dot(v: Vector, b: Vector) -> float:
    return v.x * b.x + v.y * b.y + v.z * b.z

def isEqual(a, b):
    return a.x == b.x and a.y == b.y and a.z == b.z
