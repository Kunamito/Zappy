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
#include "map.h"
#include "queries/commands.h"
#include "server.h"

bool map_size(server_t *server, size_t index, char const *)
{
    char buffer[128] = {0};

    if (snprintf(buffer, 127, "msz %lu %lu\n", server->map.size.x,
            server->map.size.x)
        == EOF) {
        return send_string(&client_infos(server, index)->to_send, "suc\n");
    }
    return send_string(&client_infos(server, index)->to_send, buffer);
}

bool tile_content(server_t *server, size_t index, char const *command)
{
    char buffer[1000] = {0};
    size_t x = 0;
    size_t y = 0;
    size_t const *inv = server->map.map[x][y].inventory;

    if (sscanf(command, "%lu %lu\n", &x, &y) == EOF) {
        return send_string(&client_infos(server, index)->to_send, "suc\n");
    }
    snprintf(buffer, 200, "bct %lu %lu %lu %lu %lu %lu %lu %lu %lu\n", x, y,
        inv[0], inv[1], inv[2], inv[3], inv[4], inv[5], inv[6]);
    return send_string(&client_infos(server, index)->to_send, buffer);
}

bool all_tile_content(server_t *server, size_t index, char const *command)
{
    char buffer[4096] = {0};
    char *curr_buffer = buffer;
    size_t x = 0;
    size_t y = 0;
    size_t const *inv = NULL;

    if (sscanf(command, "%lu %lu\n", &x, &y) == EOF) {
        return send_string(&client_infos(server, index)->to_send, "suc\n");
    }
    for (size_t y = 0; y < server->map.size.y; ++y) {
        for (size_t x = 0; x < server->map.size.x; ++x) {
            inv = server->map.map[y][x].inventory;
            curr_buffer += snprintf(curr_buffer, 200,
                "bct %lu %lu %lu %lu %lu %lu %lu %lu %lu\n", x, y, inv[0],
                inv[1], inv[2], inv[3], inv[4], inv[5], inv[6]);
        }
    }
    return send_string(&client_infos(server, index)->to_send, buffer);
}
