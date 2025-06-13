/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** interactions
*/

#include <stdio.h>
#include <string.h>
#include "game_infos.h"
#include "inventory.h"
#include "map.h"
#include "names/direction.h"
#include "names/ressource.h"
#include "server.h"
#include "queries/commands.h"
#include "vector.h"

bool dup_player(server_t *server, size_t index, char const *)
{
    pos_t const *pos = &server->client_infos[index].game_info->pos;
    team_infos_t *team = &server->team_infos
        [server->client_infos[index].team_id];

    if ((team->max_clients -
        (team->current_clients + vector_size(team->egg_vector))) > 0) {
            team->egg_vector = push_back_vector(team->egg_vector, pos);
        if (!team->egg_vector) {
            return false;
        }
    }
    return send_ok(server, index);
}

static bool eject_player(server_t *server,
    client_infos_t *client, direction_t dir, size_t *counter)
{
    char buffer[128] = {0};

    *counter += 1;
    client->game_info->pos.x = (client->game_info->pos.x +
        MOVEMENT_TAB[dir].x) % server->map.size.x;
    client->game_info->pos.y = (client->game_info->pos.y +
        MOVEMENT_TAB[dir].y) % server->map.size.y;
    snprintf(buffer, 127, "eject: %s\n", DIRECTION_NAMES[dir]);
    return send_string(&client->to_send, buffer);
}

static void remove_team_eggs(pos_t *pos, team_infos_t *team, size_t *counter)
{
    for (size_t i = 0; i < vector_size(team->egg_vector); i++) {
        if ((pos->x == team->egg_vector[i].x) &&
            (pos->y == team->egg_vector[i].y)) {
                *counter += 1;
                pop_index_vector(team->egg_vector, i, NULL);
        }
    }
}

bool eject_players(server_t *server, size_t index, char const *)
{
    direction_t dir = server->client_infos[index].game_info->direction;
    pos_t *pos = &server->client_infos[index].game_info->pos;
    size_t counter = 0;

    for (size_t i = 0; i < (vector_size(server->client_infos)); i++) {
        if (i != index && server->client_infos[i].type == PLAYER &&
            (pos->x == server->client_infos[i].game_info->pos.x &&
                pos->y == server->client_infos[i].game_info->pos.y) &&
            !eject_player(server, &server->client_infos[i], dir, &counter)) {
            return false;
        }
    }
    for (size_t i = 0; i < vector_size(server->team_infos); i++) {
        remove_team_eggs(&server->client_infos[index].game_info->pos,
            &server->team_infos[i], &counter);
    }
    return counter == 0 ? send_ko(server, index, "") : send_ok(server, index);
}

static bool take_ressource(server_t *server,
    size_t index, ressource_t ressource)
{
    pos_t *pos = &server->client_infos[index].game_info->pos;

    if (server->map.map[pos->y][pos->x].inventory[ressource] <= 0) {
        return false;
    }
    set_ressource(&server->map, ressource, pos, -1);
    server->client_infos[index].game_info->inventory[ressource] += 1;
    return true;
}

bool take_object(server_t *server, size_t index, char const *args)
{
    while (*args == ' ')
        args++;
    for (size_t i = 0; i < NB_RESSOURCE; i++) {
        if (strcmp(args, RESSOURCES_NAMES[i]) == 0) {
            return take_ressource(server, index, i) ?
                send_ok(server, index) : send_ko(server, index, "");
        }
    }
    return send_ko(server, index, "");
}

static bool drop_ressource(server_t *server,
    size_t index, ressource_t ressource)
{
    pos_t *pos = &server->client_infos[index].game_info->pos;

    if (server->client_infos[index].game_info->inventory[ressource] <= 0) {
        return false;
    }
    server->map.map[pos->y][pos->x].inventory[ressource] += 1;
    server->client_infos[index].game_info->inventory[ressource] -= 1;
    return true;
}

bool set_object(server_t *server, size_t index, char const *args)
{
    while (*args == ' ')
        args++;
    for (size_t i = 0; i < NB_RESSOURCE; i++) {
        if (strcmp(args, RESSOURCES_NAMES[i]) == 0) {
            return drop_ressource(server, index, i) ?
            send_ok(server, index) : send_ko(server, index, "");
        }
    }
    return send_ko(server, index, "");
}
