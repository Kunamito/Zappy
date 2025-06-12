/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** infos
*/

#include <math.h>
#include <stdio.h>
#include "game_infos.h"
#include "map.h"
#include "math_vector.h"
#include "queries/commands.h"
#include "server.h"
#include "vector.h"

static double vector_norm(math_vector_t *vector)
{
    return sqrt((vector->x * vector->x) + (vector->y * vector->y));
}

static void update_hit(map_t const *map,
    pos_t const *receiver, pos_t *hit_tile, size_t i)
{
    hit_tile->x = (map->size.x + receiver->x + TILE_TAB[i].x) % map->size.x;
    hit_tile->y = (map->size.y + receiver->y + TILE_TAB[i].y) % map->size.y;
}

static bool is_closer(pos_t const *emmeter,
    pos_t const *receiver, pos_t const *current_best, size_t current)
{
    math_vector_t best_vect = {
        .x = (int)current_best->x - (int)emmeter->x,
        .y = (int)current_best->y - (int)emmeter->y
    };
    math_vector_t curr_vect = {
        .x = ((int)receiver->x + TILE_TAB[current].x) - (int)emmeter->x,
        .y = ((int)receiver->y + TILE_TAB[current].y) - (int)emmeter->y
    };

    return vector_norm(&curr_vect) < vector_norm(&best_vect);
}

static size_t get_number(map_t const *map,
    pos_t const *emmeter, pos_t const *receiver, direction_t receiver_dir)
{
    pos_t hit_tile = {0};
    size_t best = 0;

    for (size_t i = 0; i < TILE_TAB_SIZE; i++) {
        if (i == 0) {
            update_hit(map, receiver, &hit_tile, i);
            best = i;
            continue;
        }
        if (is_closer(emmeter, receiver, &hit_tile, i)) {
            update_hit(map, receiver, &hit_tile, i);
            best = i;
        }
    }

    return (8 + (best - (2 * receiver_dir))) % 8;;
}

static bool send_to_client(server_t *server, size_t index, size_t i, char const *args)
{
    char buffer[4096] = {0};

    if (server->client_infos[i].type != PLAYER || i == index) {
        return true;
    }
    if (server->client_infos[i].game_info->pos.x ==
        server->client_infos[index].game_info->pos.x &&
        server->client_infos[i].game_info->pos.x ==
        server->client_infos[index].game_info->pos.x) {
        (void)snprintf(buffer, sizeof(buffer) - 1, "message 0, %s\n", args);
    } else {
        (void)snprintf(buffer, sizeof(buffer) - 1, "message %ld, %s\n",
            get_number(&server->map,
                &server->client_infos[index].game_info->pos,
                &server->client_infos[i].game_info->pos,
                server->client_infos[i].game_info->direction
            ) + 1, args);
    }
    return send_string(&server->client_infos[i].to_send, buffer);
}

bool send_broadcast(server_t *server, size_t index, char const *args)
{
    while (*args == ' ') {
        args++;
    }
    for (size_t i = 0; i < vector_size(server->client_infos); i++) {
        if (!send_to_client(server, index, i, args)) {
            return false;
        }
    }
    return send_ok(server, index);
}
