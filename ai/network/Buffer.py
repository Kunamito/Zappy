##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## Buffer
##

class Buffer:
    def __init__(self, content: bytes = None, size: int = None) -> None:
        self._content: bytes = content if content is not None else b""
        self._size: int = len(self._content) if size is None else size
        self._offset: int = 0

    @property
    def content(self) -> bytes:
        return self._content

    @content.setter
    def content(self, value: int) -> None:
        self._content = value

    @property
    def size(self) -> int:
        return self._size
    
    @size.setter
    def size(self, value: int) -> None:
        self._size = value

    @property
    def offset(self) -> int:
        return self._offset

    @offset.setter
    def offset(self, value: int) -> None:
        self._offset = value
