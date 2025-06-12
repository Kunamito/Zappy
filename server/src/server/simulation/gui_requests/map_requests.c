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

#include "map.h"
#include "queries/commands.h"
#include "server.h"

bool map_size(server_t *server, size_t index, char const *command)
{
    (void) command;
    char buffer[128] = {0};

    snprintf(
        buffer, 127, "msz %lu %lu\n", server->map.size.x, server->map.size.x);
    return send_string(&server->client_infos[index].to_send, buffer);
}

bool tile_content(server_t *server, size_t index, char const *command)
{
    char buffer[1000] = {0};
    char *curr_buffer = buffer;
    unsigned long X, Y;
    sscanf(command, "%lu %lu\n", &X, &Y);

    size_t *inv = server->map.map[Y][X].inventory;

    snprintf(buffer, 200, "bct %lu %lu %lu %lu %lu %lu %lu %lu %lu\n", X, Y,
        inv[0], inv[1], inv[2], inv[3], inv[4], inv[5], inv[6]);
    return send_string(&server->client_infos[index].to_send, buffer);
}

bool all_tile_content(server_t *server, size_t index, char const *command)
{
    char buffer[4096] = {0};
    char *curr_buffer = buffer;
    unsigned long X, Y;
    sscanf(command, "%lu %lu\n", &X, &Y);

    for (size_t y = 0; y < server->map.size.y; ++y) {
        for (size_t x = 0; x < server->map.size.x; ++x) {
            size_t *inv = server->map.map[y][x].inventory;
            curr_buffer += snprintf(curr_buffer, 200,
                "bct %lu %lu %lu %lu %lu %lu %lu %lu %lu\n", x, y, inv[0],
                inv[1], inv[2], inv[3], inv[4], inv[5], inv[6]);
        }
    }
    return send_string(&server->client_infos[index].to_send, buffer);
}
