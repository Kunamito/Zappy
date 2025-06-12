##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## Protocol
##

from network.handleResponse import AIResponseHandler
from interfaces.IAI import IAI

PROTOCOL_TABLE = {
    "Forward": AIResponseHandler.moveForward,
    "Right": AIResponseHandler.turnRight,
    "Left": AIResponseHandler.turnLeft,

    "Look": AIResponseHandler.updateTiles,
    "Inventory": AIResponseHandler.updateInventory,
    "Broadcast": AIResponseHandler.broadcast,

    "Connect_nbr": AIResponseHandler.getConnectNbr,
    "Fork": AIResponseHandler.fork,
    "Eject": AIResponseHandler.ejectPlayer,

    "Take": AIResponseHandler.takeObject,
    "Set": AIResponseHandler.setObjectDown,
    "Incantation": AIResponseHandler.makeIncantation,
}
