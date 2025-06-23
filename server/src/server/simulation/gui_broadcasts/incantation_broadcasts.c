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
#include "math_vector.h"

// TODO:
bool gui_player_incantation(server_t *server, size_t i, char const *args)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "pic %s\n", args);
    return send_to_gui(server, buffer);
}

bool gui_player_incantation_end(
    server_t *server, size_t i, coord_t *tile, bool result)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "pie %d %d %s\n", tile->x, tile->y,
        result ? "ok" : "ko");
    return send_to_gui(server, buffer);
}
