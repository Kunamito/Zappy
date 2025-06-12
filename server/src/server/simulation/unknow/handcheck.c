/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** unkow
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game_infos.h"
#include "inventory.h"
#include "linked_lists.h"
#include "server.h"
#include "vector.h"


static bool send_handcheck_infos(server_t *server, size_t index)
{
    command_queue_t *tmp = calloc(1, sizeof(command_queue_t));

    if (!tmp) {
        perror("calloc");
        return false;
    }
    if (asprintf(&tmp->command, "%s\n%ld %ld\n",
        server->client_infos[index].id,
        server->client_infos[index].game_info->pos.x,
        server->client_infos[index].game_info->pos.y
        // server->map.size.x,
        // server->map.size.y
    ) < 0) {
        perror("asprintf");
        return false;
    }
    ll_push_back(&server->client_infos[index].to_send, tmp);
    return true;
}

static void init_inventory(size_t *inventory)
{
    for (size_t i = 0; i < NB_RESSOURCE; i++) {
        if (i == FOOD) {
            inventory[i] = 10;
        }
    }
}

static void init_position(server_t *server, size_t index, size_t team_index)
{
    size_t egg_index = rand() %
        vector_size(server->team_infos[team_index].egg_vector);

    server->client_infos[index].game_info->pos.x =
        server->team_infos[team_index].egg_vector[egg_index].x;
    server->client_infos[index].game_info->pos.y =
        server->team_infos[team_index].egg_vector[egg_index].y;
    pop_index_vector(server->team_infos[team_index].egg_vector,
        egg_index, NULL);
}

static bool init_player(server_t *server, size_t index, size_t team_index)
{
    server->client_infos[index].game_info = calloc(1, sizeof(game_infos_t));
    if (!server->client_infos[index].game_info) {
        perror("calloc");
        return false;
    }
    server->client_infos[index].game_info->level = 0;
    server->client_infos[index].game_info->die_time = server->now;
    init_inventory(server->client_infos[index].game_info->inventory);
    init_position(server, index, team_index);
    return true;
}

bool check_team(server_t *server, size_t index, char const *command)
{
    if (strcmp(command, "GRAPHIC") == 0) {
        server->client_infos[index].type = GRAPHICAL;
        return true;
    }
    for (size_t i = 0; i < vector_size(server->team_infos); i++) {
        if (strcmp(server->team_infos[i].name, command) == 0 &&
            (vector_size(server->team_infos[i].egg_vector) > 0)) {
            server->client_infos[index].type = PLAYER;
            server->client_infos[index].team_id = i;
            server->team_infos[i].current_clients += 1;
            return init_player(server, index, i) &&
                send_handcheck_infos(server, index);
        }
    }
    return false;
}
