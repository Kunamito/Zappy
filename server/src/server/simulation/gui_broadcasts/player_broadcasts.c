/*
** EPITECH PROJECT, 2024
** gui broadcasts
** File description:
** eggs
*/

#include <stdbool.h>
#include "names/dirs.h"
#include "queries/commands.h"
#include "server.h"

//
bool gui_player_death(server_t *server, size_t i)
{
    char buffer[256] = {0};

    snprintf(buffer, 255, "pdi #%s\n", server->client_infos[i].id);
    return send_to_gui(server, buffer);
}

//
bool gui_player_kicked(server_t *server, size_t i)
{
    char buffer[256] = {0};

    snprintf(buffer, 255, "pex #%s\n", server->client_infos[i].id);
    return send_to_gui(server, buffer);
}

//
bool gui_player_connection(server_t *server, size_t i)
{
    char buffer[256] = {0};

    snprintf(buffer, 255, "pnw #%s %lu %lu %c %lu %s\n",
        server->client_infos[i].id, server->client_infos[i].game_info->pos.x,
        server->client_infos[i].game_info->pos.y,
        DIR_NAMES[server->client_infos[i].game_info->direction],
        server->client_infos[i].game_info->level + 1,
        server->team_infos[server->client_infos[i].team_id].name);
    return send_to_gui(server, buffer);
}

//
bool gui_player_broadcast(server_t *server, size_t i, char const *args)
{
    char buffer[4096] = {0};

    snprintf(buffer, 4095, "pbc #%s %s\n", server->client_infos[i].id, args);
    return send_to_gui(server, buffer);
}
