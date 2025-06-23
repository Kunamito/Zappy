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

bool gui_player_lay_egg(server_t *server, size_t i)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "pfk #%s\n", client_infos(server, i)->id);
    return send_to_gui(server, buffer);
}

bool gui_player_egg_born(server_t *server, size_t i, int eggn)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "ebo #%d\n", eggn);
    return send_to_gui(server, buffer);
}

bool gui_player_egg_death(server_t *server, size_t i, int eggn)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "edi #%d\n", eggn);
    return send_to_gui(server, buffer);
}

bool gui_player_egg_layed(
    server_t *server, size_t i, int eggn, coord_t *coords)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "enw #%d #%s %d %d\n", eggn,
        client_infos(server, i)->id, coords->x, coords->y);
    return send_to_gui(server, buffer);
}
