/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** infos
*/

#include "incantation.h"
#include "game_infos.h"
#include "inventory.h"
#include "linked_lists.h"
#include "map.h"
#include "server.h"
#include "vector.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "queries/commands.h"
#include "getters.h"

static bool send_kos(client_infos_t **player_vector)
{
    for (size_t i = 0; i < vector_size(player_vector); i++) {
        if (!send_string(&player_vector[i]->to_send, "ko\n")) {
            return false;
        }
    }
    return true;
}

static client_infos_t **get_incantation_clients(
    server_t *server, size_t evo_id)
{
    client_infos_t **clients = init_vector(sizeof(client_infos_t *));
    client_infos_t *tmp = NULL;

    if (!clients) {
        return NULL;
    }
    for (size_t i = 0; i < vector_size(server->client_infos); i++) {
        if (client_infos(server, i)->type != PLAYER ||
            game_infos(server, i)->evo_id != evo_id) {
            continue;
        }
        tmp = &server->client_infos[i];
        clients = push_back_vector(clients, &tmp);
        if (!clients) {
            perror("push_back_vector");
            return NULL;
        }
    }
    return clients;
}

static bool send_level(client_infos_t *client)
{
    command_queue_t *tmp = calloc(1, sizeof(command_queue_t));

    if (!tmp) {
        perror("calloc");
        return false;
    }
    if (asprintf(&tmp->command, "Current level: %ld\n",
        client->game_info->level + 1) == -1) {
        perror("asprintf");
        free(tmp);
        return false;
    }
    ll_push_back(&client->to_send, tmp);
    return true;
}

static bool update_clients(client_infos_t **player_vector)
{
    for (size_t i = 0; i < vector_size(player_vector); i++) {
        player_vector[i]->game_info->level += 1;
        if (!send_level(player_vector[i])) {
            return false;
        }
    }
    return true;
}

void consume_ingredients(server_t *server, pos_t const *pos, size_t level)
{
    for (size_t i = 1; i < NB_RESSOURCE; i++) {
        set_ressource(&server->map, i, pos, -EVO_TAB[level].infos[i]);
    }
}

bool finish_incantation(server_t *server, size_t index, char const *)
{
    client_infos_t **player_vector = get_incantation_clients(server,
        game_infos(server, index)->evo_id);
    bool r_value = true;
    pos_t const *pos = &game_infos(server, index)->pos;

    if (!player_vector) {
        return false;
    }
    if (!check_ingredients(&server->map.map[pos->y][pos->x],
        game_infos(server, index)->level)) {
        gui_player_incantation_end(server,
            index, &game_infos(server, index)->pos, true);
        return send_kos(player_vector);
    }
    r_value = update_clients(player_vector);
    consume_ingredients(server, pos, game_infos(server, index)->level);
    free_vector(player_vector, NULL);
    gui_player_incantation_end(server,
        index, &game_infos(server, index)->pos, true);
    return r_value;
}
