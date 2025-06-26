##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## Binary info
##

class BinaryInfo():
    def __init__(self, Port : int, Host : str, teamName : str) -> None:
        self.port : int = Port
        self.host : str = Host
        self.teamName : str = teamName

    def __str__(self):
        return "./zappy_ai -p {} -n {} -h {}".format(self.port, self.teamName, self.host)
