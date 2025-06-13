/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** moving
*/

#include "game_infos.h"
#include "server.h"
#include "queries/commands.h"
#include "getters.h"

bool move_forward(server_t *server, size_t index, char const *)
{
    move_infos_t const *dir =
        &MOVEMENT_TAB[game_infos(server, index)->direction];
        pos_t *pos = &game_infos(server, index)->pos;

    pos->x = (server->map.size.x + pos->x + dir->x) % server->map.size.x;
    pos->y = (server->map.size.y + pos->y + dir->y) % server->map.size.y;
    printf("x: %ld, y:%ld\n", pos->x, pos->y);
    return send_ok(server, index);
}

bool turn_right(server_t *server, size_t index, char const *)
{
    game_infos(server, index)->direction =
        (4 + ((int)game_infos(server, index)->direction - 1)) % 4;
    return send_ok(server, index);
}

bool turn_left(server_t *server, size_t index, char const *)
{
    game_infos(server, index)->direction =
        (4 + ((int)game_infos(server, index)->direction + 1)) % 4;
    return send_ok(server, index);
}
