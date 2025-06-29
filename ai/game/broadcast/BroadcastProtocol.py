##
## EPITECH PROJECT, 2025
## B-YEP-400-PAR-4-1-zappy-abel.daverio
## File description:
## BroadcastProtocol
##

from game.broadcast.HandleBroadcast import BroadcastMessageHandler

BROADCAST_PROTOCOL_TABLE = {
    "ElevationInProgress": BroadcastMessageHandler.elevationInProgress,
    "ElevationCancelled": BroadcastMessageHandler.elevationCancel,
    "ElevationStarting": BroadcastMessageHandler.elevationStarting,

    "Forked": BroadcastMessageHandler.forked,
}
