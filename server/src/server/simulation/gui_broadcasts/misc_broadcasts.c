/*
** EPITECH PROJECT, 2024
** gui broadcasts
** File description:
** eggs
*/

#include <stdbool.h>
#include "getters.h"
#include "names/dirs.h"
#include "queries/commands.h"
#include "server.h"
#include "vector.h"

bool gui_player_drop_ressource(server_t *server, size_t i, int ressource)
{
    char buffer[4096] = {0};

    snprintf(
        buffer, 4095, "pdr #%s %d\n", client_infos(server, i)->id, ressource);
    return send_to_gui(server, buffer);
}

bool gui_player_collect(server_t *server, size_t i, int ressource)
{
    char buffer[4096] = {0};

    snprintf(
        buffer, 4095, "pgt #%s %d\n", client_infos(server, i)->id, ressource);
    return send_to_gui(server, buffer);
}

bool gui_end_of_game(server_t *server, char const *winnerTeam)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "seg %s\n", winnerTeam);
    return send_to_gui(server, buffer);
}

bool gui_message(server_t *server, char const *msg)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "smg %s\n", msg);
    return send_to_gui(server, buffer);
}

static bool player(server_t *server, size_t index, int i)
{
    char buffer[4096] = {0};

    snprintf(buffer, 255, "pnw #%s %lu %lu %c %lu %s\n",
        server->client_infos[i].id, server->client_infos[i].game_info->pos.x,
        server->client_infos[i].game_info->pos.y,
        DIR_NAMES[server->client_infos[i].game_info->direction],
        server->client_infos[i].game_info->level,
        server->team_infos[server->client_infos[i].team_id].name);
    return send_string(&client_infos(server, index)->to_send, buffer);
}

static bool egg(
    server_t *server, size_t, egg_t const *egg, char const *teamname)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "enw #%s #%s %lu %lu\n", egg->id, teamname,
        egg->pos.x, egg->pos.y);
    return send_to_gui(server, buffer);
}

static bool welcome_team(server_t *server, size_t index, size_t i)
{
    for (size_t e = 0; e < vector_size(server->team_infos[i].egg_vector);
        e++) {
        if (!egg(server, index, &server->team_infos[i].egg_vector[e],
                server->team_infos[i].name)) {
            return false;
        }
    }
    return true;
}

bool welcome_bundle(server_t *server, size_t index)
{
    for (size_t i = 0; i < vector_size(server->client_infos); i++) {
        if (server->client_infos[i].type == PLAYER
            && !player(server, index, i)) {
            return false;
        }
    }
    for (size_t i = 0; i < vector_size(server->team_infos); i++) {
        if (!welcome_team(server, index, i)) {
            return false;
        }
    }
    return true;
}
