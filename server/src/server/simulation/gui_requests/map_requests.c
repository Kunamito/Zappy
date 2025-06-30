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

#include "getters.h"
#include "inventory.h"
#include "map.h"
#include "queries/commands.h"
#include "server.h"

bool map_size(server_t *server, size_t index, char const *)
{
    char buffer[128] = {0};

    if (snprintf(buffer, 127, "msz %lu %lu\n", server->map.size.x,
            server->map.size.y)
        == EOF) {
        return send_string(&client_infos(server, index)->to_send, "suc\n");
    }
    return send_string(&client_infos(server, index)->to_send, buffer);
}

static bool send_tile_content(
    server_t *server, size_t index, size_t x, size_t y)
{
    char buffer[1024] = {0};
    size_t const *inv = server->map.map[y][x].inventory;

    snprintf(buffer, 1023, "bct %lu %lu %lu %lu %lu %lu %lu %lu %lu\n", x, y,
        inv[FOOD], inv[LINEMATE], inv[DERAUMERE], inv[SIBUR], inv[MENDIANE],
        inv[PHIRAS], inv[THYSTAME]);
    return send_string(&client_infos(server, index)->to_send, buffer);
}

bool tile_content(server_t *server, size_t index, char const *command)
{
    size_t x = 0;
    size_t y = 0;

    if (sscanf(command, "%lu %lu\n", &x, &y) == EOF) {
        return send_string(&client_infos(server, index)->to_send, "suc\n");
    }
    return send_tile_content(server, index, x, y);
}

static bool send_row(server_t *server, size_t index, size_t y)
{
    for (size_t x = 0; x < server->map.size.x; ++x) {
        if (!send_tile_content(server, index, x, y)) {
            return false;
        }
    }
    return true;
}

bool all_tile_content(server_t *server, size_t index, char const *)
{
    for (size_t y = 0; y < server->map.size.y; ++y) {
        if (!send_row(server, index, y)) {
            return false;
        }
    }
    return true;
}
