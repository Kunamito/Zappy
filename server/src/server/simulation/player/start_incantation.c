/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** infos
*/

#include "game_infos.h"
#include "inventory.h"
#include "map.h"
#include "server.h"
#include "vector.h"
#include "incantation.h"
#include <stdio.h>
#include <stdlib.h>
#include "queries/commands.h"

static bool check_client(client_infos_t const *client,
    pos_t const *pos, size_t level)
{
    return (client->type != PLAYER ||
        client->game_info->level != level ||
        client->game_info->pos.x != pos->x ||
        client->game_info->pos.y != pos->y);
}

static client_infos_t **get_clients(
    server_t const *server, pos_t const *pos, size_t level)
{
    client_infos_t **client_vector = init_vector(sizeof(client_infos_t *));
    client_infos_t *tmp = NULL;

    if (!client_vector) {
        return NULL;
    }
    for (size_t i = 0; i < (vector_size(server->client_infos)); i++) {
        if (check_client(&server->client_infos[i], pos, level)) {
            continue;
        }
        tmp = &server->client_infos[i];
        client_vector = push_back_vector(client_vector, &tmp);
        if (!client_vector) {
            return NULL;
        }
    }
    return client_vector;
}

bool check_ingredients(tile_infos_t *tile, size_t level)
{
    evolution_infos_t const *infos = &(EVO_TAB[level]);

    for (size_t i = 1; i < NB_RESSOURCE; i++) {
        if (tile->inventory[i] < infos->infos[i]) {
            return false;
        }
    }
    return true;
}

static client_infos_t **get_incantation_clients(
    server_t const *server, size_t index)
{
    pos_t const *pos = &server->client_infos[index].game_info->pos;

    if (!check_ingredients(&server->map.map[pos->y][pos->x],
        server->client_infos[index].game_info->level)) {
        return NULL;
    }
    return get_clients(server, pos,
        server->client_infos[index].game_info->level);
}

static bool send_incantation_ok(client_infos_t *client)
{
    return send_string(&client->to_send, "Elevation underway\n");
}

static bool update_clients(server_t *server,
    size_t index, client_infos_t **player_vector)
{
    for (size_t i = 0; i < vector_size(player_vector); i++) {
        player_vector[i]->game_info->evo_id = server->evolution_counter;
        player_vector[i]->awaiting_command.timer +=
            ((300 * 1000) / server->frequency);
        if (!send_incantation_ok(player_vector[i])) {
            return false;
        }
    }
    server->evolution_counter += 1;
    server->client_infos[index].awaiting_command.command =
        (bool (*)(void *, size_t, const char *))finish_incantation;
    return true;
}

bool incantate(server_t *server, size_t index, char const *)
{
    client_infos_t **player_vector =
        get_incantation_clients(server, index);
    bool r_value = true;

    if (!player_vector || (vector_size(player_vector) <
        EVO_TAB[server->client_infos[index].
            game_info->level].infos[PLAYER_REQUIRED])) {
        send_ko(server, index, "");
        free_vector(player_vector, NULL);
        return true;
    }
    r_value = update_clients(server, index, player_vector);
    free_vector(player_vector, NULL);
    return r_value;
}
