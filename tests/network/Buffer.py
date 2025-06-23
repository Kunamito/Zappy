##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## Buffer
##

class Buffer:
    def __init__(self, content : bytes = None, size : int = 0):
        if (content == None or size == 0):
            self.content : bytes = b''
            self.size = 0
        else:
            self.content : bytes = content
            self.size : int = size
        self.offset : int = 0
