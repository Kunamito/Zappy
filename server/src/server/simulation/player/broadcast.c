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

static math_vector_t get_best_vector(
    map_t const *map, pos_t const *emmeter, pos_t const *receiver)
{
    math_vector_t current = {
        .x = (int)receiver->x - (int)emmeter->x,
        .y = (int)receiver->y - (int)emmeter->y
    };

    return current;
}

static math_vector_t normalize_vector(math_vector_t *vector)
{
    double norm = vector_norm(vector);

    return (math_vector_t){
        .x = vector->x / norm,
        .y = vector->y / norm,
    };
}

static bool is_near(math_vector_t *current, pos_t const *pos) {
    return round(fabs(current->x - (double)pos->x)) <= 1.1 &&
        round(fabs(current->y - (double)pos->y)) <= 1.1;
}

static size_t get_right_case(pos_t const *hit, pos_t const *receiver)
{
    int x = hit->x - receiver->x;
    int y = hit->y - receiver->y;

    for (size_t i = 0; i < TILE_TAB_SIZE; i++) {
        if (x == TILE_TAB[i].x && y == TILE_TAB[i].y) {
            return i;
        }
    }
    printf("NOT FOUND\n");
    printf("x: %d y: %d", x, y);
    return 0;
}

static size_t get_case_number(
    pos_t const *hit, pos_t const *receiver, direction_t dir)
{
    size_t raw_nb = get_right_case(hit, receiver);

    return (8 + (raw_nb - (2 * dir))) % 8;
}

static size_t get_number(map_t const *map,
    pos_t const *emmeter, pos_t const *receiver, direction_t receiver_dir)
{
    math_vector_t vect = get_best_vector(map, emmeter, receiver);
    math_vector_t dir = normalize_vector(&vect);
    math_vector_t current = {emmeter->x, emmeter->y};
    pos_t hit_tile = {0};

    while (!is_near(&current, receiver)) {
        current.x += dir.x;
        current.y += dir.y;
    }
    hit_tile.x = current.x;
    hit_tile.y = current.y;
    printf("hit: %ld    %ld\n", hit_tile.x, hit_tile.y);
    return get_case_number(&hit_tile, receiver, receiver_dir);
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
                server->client_infos[index].game_info->direction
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
