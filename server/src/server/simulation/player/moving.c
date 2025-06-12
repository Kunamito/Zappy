/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** moving
*/

#include "game_infos.h"
#include "server.h"
#include "queries/commands.h"

bool move_forward(server_t *server, size_t index, char const *)
{
    move_infos_t const *dir =
        &MOVEMENT_TAB[server->client_infos[index].game_info->direction];
    pos_t *pos = &server->client_infos[index].game_info->pos;

    pos->x = (server->map.size.x + pos->x + dir->x) % server->map.size.x;
    pos->y = (server->map.size.y + pos->y + dir->y) % server->map.size.y;
    printf("x: %ld, y:%ld\n", pos->x, pos->y);
    return send_ok(server, index);
}

bool turn_right(server_t *server, size_t index, char const *)
{
    server->client_infos[index].game_info->direction =
        (4 + ((int)server->client_infos[index].game_info->direction - 1)) % 4;
    printf("%d\n", server->client_infos[index].game_info->direction);
    return send_ok(server, index);
}

bool turn_left(server_t *server, size_t index, char const *)
{
    server->client_infos[index].game_info->direction =
        (4 + ((int)server->client_infos[index].game_info->direction + 1)) % 4;
    printf("%d\n", server->client_infos[index].game_info->direction);
    return send_ok(server, index);
}
