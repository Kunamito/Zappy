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

//
bool gui_player_lay_egg(server_t *server, size_t i)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "pfk #%s\n", client_infos(server, i)->id);
    return send_to_gui(server, buffer);
}

//
bool gui_player_egg_born(server_t *server, size_t, egg_t *egg)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "ebo #%s\n", egg->id);
    return send_to_gui(server, buffer);
}

//
bool gui_player_egg_death(server_t *server, size_t, egg_t *egg)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "edi #%s\n", egg->id);
    return send_to_gui(server, buffer);
}

//
bool gui_player_egg_layed(server_t *server, size_t i, egg_t *egg)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "enw #%s #%s %lu %lu\n", egg->id,
        client_infos(server, i)->id, egg->pos.x, egg->pos.y);
    return send_to_gui(server, buffer);
}
