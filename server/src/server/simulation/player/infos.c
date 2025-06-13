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
#include "game_infos.h"
#include "inventory.h"
#include "look_infos.h"
#include "map.h"
#include "names/ressource.h"
#include "server.h"
#include "queries/commands.h"
#include "vector.h"


static void print_players(char **buffer,
    server_t *server, pos_t const *pos, char *origin)
{
    for (size_t i = 0; i < vector_size(server->client_infos); i++) {
        if (server->client_infos[i].type == PLAYER &&
            server->client_infos[i].game_info->pos.x == pos->x &&
            server->client_infos[i].game_info->pos.y == pos->y) {
            *buffer +=
                snprintf(*buffer, 9090 - (*buffer - origin), " player");
        }
    }
}

static void print_ressources(
    char **buffer, server_t *server, pos_t const *pos, char *origin)
{
    tile_infos_t *tile = &server->map.map[pos->y][pos->x];

    for (size_t i = 0; i < NB_RESSOURCE; i++) {
        if (tile->inventory[i] == 0) {
            continue;
        }
        for (size_t i = 0; i < tile->inventory[i]; i++) {
            *buffer += snprintf(*buffer, 9090 - (*buffer - origin),
                " %s", RESSOURCES_NAMES[i]);
        }
    }
}

static void print_tile(char **buffer,
    server_t *server, pos_t const *pos, char *origin)
{
    if (*buffer - origin != 0) {
        *buffer += snprintf(*buffer, 9090 - (*buffer - origin), ",");
    }
    print_players(buffer, server, pos, origin);
    print_ressources(buffer, server, pos, origin);
}

void print_side(look_infos_t *look_infos, int way, char **buffer, char *origin)
{
    pos_t pos = {
        .x = look_infos->current_pos->x,
        .y = look_infos->current_pos->y
    };
    move_infos_t dir = {
        .x = ((abs(look_infos->dir->x) - 1) * (look_infos->dir->y)) * way,
        .y = ((abs(look_infos->dir->y) - 1) * (look_infos->dir->x)) * way,
    };

    printf("dir: %d   %d\n", dir.x, dir.y);
    for (size_t i = 0; i < look_infos->depth; i++) {
        pos.x = (look_infos->server->map.size.x + (look_infos->current_pos->x +
            ((i + 1) * dir.x))) % look_infos->server->map.size.x;
        pos.y = (look_infos->server->map.size.y + (look_infos->current_pos->y +
            ((i + 1) * dir.y))) % look_infos->server->map.size.y;
        printf("pos: %ld   %ld\n", pos.x, pos.y);
        print_tile(buffer, look_infos->server, &pos, origin);
    }
}

static void look_map(look_infos_t *infos, char **buffer, char *origin)
{
    for (size_t i = 0; i <= infos->server->client_infos[infos->index]
        .game_info->level + 1; i++) {
        infos->depth = i;
        infos->current_pos->x = (infos->server->map.size.x +
            (infos->server->client_infos[infos->index].game_info->pos.x +
                ((infos->dir->x * i)))) % infos->server->map.size.x;
        infos->current_pos->y = (infos->server->map.size.y +
            (infos->server->client_infos[infos->index].game_info->pos.y +
                ((infos->dir->y * i)))) % infos->server->map.size.y;
        print_side(infos, infos->dir->x != 0 ? 1 : -1, buffer, origin);
        print_tile(buffer, infos->server, infos->current_pos, origin);
        print_side(infos, infos->dir->x != 0 ? -1 : 1, buffer, origin);
    }
}

bool look(server_t *server, size_t index, char const *)
{
    pos_t pos = {0};
    look_infos_t infos = {
        .current_pos = &pos,
        .depth = 0,
        .dir = &MOVEMENT_TAB
            [server->client_infos[index].game_info->direction],
        .server = server,
        .index = index,
    };
    char origin[9092] = {0};
    char *buffer = origin;

    look_map(&infos, &buffer, origin);
    origin[0] = '[';
    snprintf(buffer, (buffer - origin), "]\n");
    buffer[0] = ']';
    buffer[1] = '\n';
    return send_string(&server->client_infos[index].to_send, origin);
}

bool send_inventory(server_t *server, size_t index, char const *)
{
    char buffer[4096] = "[";
    size_t curr_len = 1;

    for (size_t i = 0; i < NB_RESSOURCE; i++) {
        if (i != 0) {
            curr_len += snprintf(buffer + curr_len, 4095 - curr_len, ", ");
        }
        curr_len += snprintf(buffer + curr_len, 4095 - curr_len, "%s %ld",
            RESSOURCES_NAMES[i],
            server->client_infos[index].game_info->inventory[i]
        );
    }
    snprintf(buffer + curr_len, 4095 - curr_len, "]\n");
    return send_string(&server->client_infos[index].to_send, buffer);
}

bool send_connection_nb(server_t *server, size_t index, char const *)
{
    size_t size = vector_size(
        server->team_infos[server->client_infos[index].team_id].egg_vector
    );
    char buffer[128] = {0};

    snprintf(buffer, 127, "%ld\n", size);
    return send_string(&server->client_infos[index].to_send, buffer);
}
