/*
** EPITECH PROJECT, 2024
** gui broadcasts
** File description:
** eggs
*/

#include <stdbool.h>
#include "game_infos.h"
#include "getters.h"
#include "queries/commands.h"
#include "server.h"
#include "math_vector.h"
#include "vector.h"

bool gui_player_incantation(server_t *server,
    client_infos_t **players, pos_t const *pos)
{
    char buffer[4096] = {0};
    size_t len = 0;

    len += snprintf(buffer + len, 4095 - len, "pic %ld %ld", pos->x, pos->y);
    for (size_t i = 0; i < vector_size(players); i++) {
        len += snprintf(buffer + len, 4095 - len, " %s", players[i]->id);
    }
    len += snprintf(buffer + len, 4095 - len, "\n");
    return send_to_gui(server, buffer);
}

bool gui_player_incantation_end(
    server_t *server, size_t i, pos_t *tile, bool result)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "pie %ld %ld %s\n", tile->x, tile->y,
        result ? "ok" : "ko");
    return send_to_gui(server, buffer);
}
