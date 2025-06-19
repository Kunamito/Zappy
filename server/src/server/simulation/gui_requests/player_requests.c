/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** infos
*/

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <uuid/uuid.h>

#include "getters.h"
#include "names/direction.h"
#include "queries/commands.h"
#include "server.h"
#include "game_infos.h"

bool player_position(server_t *server, size_t index, char const *command)
{
    char buffer[1024] = {0};
    char n[UUID_STR_LEN] = {0};
    client_infos_t *p = NULL;

    if (sscanf(command, " #%s", n) == EOF) {
        return send_string(&client_infos(server, index)->to_send, "suc\n");
    }
    p = client_infos_id(server, n);
    if (p == NULL) {
        return send_string(&client_infos(server, index)->to_send, "suc\n");
    }
    snprintf(buffer, 127, "ppo #%s %lu %lu %c\n", n, p->game_info->pos.x,
        p->game_info->pos.y,
        DIR_NAMES[server->client_infos[index].game_info->direction]);
    return send_string(&client_infos(server, index)->to_send, buffer);
}

bool player_level(server_t *server, size_t index, char const *command)
{
    char buffer[128] = {0};
    char n[UUID_STR_LEN] = {0};
    client_infos_t *p = NULL;

    if (sscanf(command, " #%s", n) == EOF) {
        return send_string(&client_infos(server, index)->to_send, "suc\n");
    }
    p = client_infos_id(server, n);
    if (p == NULL) {
        return send_string(&client_infos(server, index)->to_send, "suc\n");
    }
    snprintf(buffer, 127, "plv #%s %lu\n", n, p->game_info->level);
    return send_string(&client_infos(server, index)->to_send, buffer);
}

bool player_inventory(server_t *server, size_t index, char const *command)
{
    char buffer[1024] = {0};
    client_infos_t *p = NULL;
    char n[UUID_STR_LEN] = {0};
    size_t *inv = NULL;

    if (sscanf(command, " #%s", n) == EOF) {
        return send_string(&client_infos(server, index)->to_send, "suc\n");
    }
    p = client_infos_id(server, n);
    if (p == NULL) {
        return send_string(&client_infos(server, index)->to_send, "suc\n");
    }
    inv = p->game_info->inventory;
    snprintf(buffer, 1023, "pin #%s %lu %lu %lu %lu %lu %lu %lu %lu %lu\n", n,
        p->game_info->pos.x, p->game_info->pos.y, inv[0], inv[1], inv[2],
        inv[3], inv[4], inv[5], inv[6]);
    return send_string(&client_infos(server, index)->to_send, buffer);
}
