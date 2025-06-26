/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** unkow
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "getters.h"
#include "inventory.h"
#include "queries/commands.h"
#include "server.h"
#include "vector.h"
#include "game_infos.h"
#include "linked_lists.h"

static bool send_handcheck_infos(server_t *server, size_t index)
{
    command_queue_t *tmp = calloc(1, sizeof(command_queue_t));

    if (!tmp) {
        perror("calloc");
        return false;
    }
    if (asprintf(&tmp->command, "%s\n%ld %ld\n",
            client_infos(server, index)->id, server->map.size.x,
            server->map.size.y)
        < 0) {
        perror("asprintf");
        return false;
    }
    ll_push_back(&client_infos(server, index)->to_send, tmp);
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
    size_t egg_index =
        rand() % vector_size(server->team_infos[team_index].egg_vector);

    gui_player_egg_born(
        server, 0, &server->team_infos[team_index].egg_vector[egg_index]);
    game_infos(server, index)->pos.x =
        server->team_infos[team_index].egg_vector[egg_index].pos.x;
    game_infos(server, index)->pos.y =
        server->team_infos[team_index].egg_vector[egg_index].pos.y;
    pop_index_vector(
        server->team_infos[team_index].egg_vector, egg_index, NULL);
    game_infos(server, index)->direction = rand() % NB_DIRECTION;
}

static bool init_player(server_t *server, size_t index, size_t team_index)
{
    client_infos(server, index)->game_info = calloc(1, sizeof(game_infos_t));
    if (!game_infos(server, index)) {
        perror("calloc");
        return false;
    }
    game_infos(server, index)->level = 0;
    game_infos(server, index)->die_time = server->now;
    init_inventory(game_infos(server, index)->inventory);
    init_position(server, index, team_index);
    gui_player_connection(server, index);
    return true;
}

bool check_team(server_t *server, size_t index, char const *command)
{
    if (strcmp(command, "GRAPHIC") == 0) {
        client_infos(server, index)->type = GRAPHICAL;
        welcome_bundle(server, index);
        return true;
    }
    for (size_t i = 0; i < vector_size(server->team_infos); i++) {
        if (strcmp(server->team_infos[i].name, command) == 0
            && (vector_size(server->team_infos[i].egg_vector) > 0)) {
            client_infos(server, index)->type = PLAYER;
            client_infos(server, index)->team_id = i;
            server->team_infos[i].current_clients += 1;
            return init_player(server, index, i)
                && send_handcheck_infos(server, index);
        }
    }
    return false;
}
