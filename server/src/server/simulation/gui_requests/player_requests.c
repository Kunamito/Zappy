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

#include "queries/commands.h"
#include "server.h"
#include "game_infos.h"

bool player_position(server_t *server, size_t index, char const *command)
{
    char buffer[128] = {0};
    unsigned long n;
    sscanf(command, "#%lu\n", &n);
    client_infos_t *p = &server->client_infos[n];

    snprintf(buffer, 127, "ppo #%lu %lu %lu %u\n", n, p->game_info->pos.x,
        p->game_info->pos.y, p->game_info->direction);
    return send_string(&server->client_infos[index].to_send, buffer);
}

bool player_level(server_t *server, size_t index, char const *command)
{
    char buffer[128] = {0};
    unsigned long n;
    sscanf(command, "#%lu\n", &n);
    client_infos_t *p = &server->client_infos[n];

    snprintf(buffer, 127, "plv #%lu %lu\n", n, p->game_info->level);
    return send_string(&server->client_infos[index].to_send, buffer);
}

bool player_inventory(server_t *server, size_t index, char const *command)
{
    char buffer[1001] = {0};
    unsigned long n;
    sscanf(command, "#%lu\n", &n);
    client_infos_t *p = &server->client_infos[n];
    size_t *inv = p->game_info->inventory;

    snprintf(buffer, 1000, "pin %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu\n", n,
        p->game_info->pos.x, p->game_info->pos.y, inv[0], inv[1], inv[2],
        inv[3], inv[4], inv[5], inv[6]);

    return send_string(&server->client_infos[index].to_send, buffer);
}
