/*
** EPITECH PROJECT, 2024
** gui broadcasts
** File description:
** eggs
*/

#include <stdbool.h>
#include "getters.h"
#include "queries/commands.h"
#include "server.h"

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

bool gui_end_of_game(server_t *server, size_t i, char const *winnerTeam)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "seg %s\n", winnerTeam);
    return send_to_gui(server, buffer);
}

bool gui_message(server_t *server, size_t i, char const *msg)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "smg %s\n", msg);
    return send_to_gui(server, buffer);
}
