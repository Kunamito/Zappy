/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <stdlib.h>
#include <string.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include "arguments.h"
#include "game_infos.h"
#include "server.h"
#include "vector.h"

static bool init_eggs(server_t *server, team_infos_t *tmp)
{
    pos_t pos = {.x = (rand() % server->map.size.x),
        .y = (rand() % server->map.size.y)};

    tmp->egg_vector = init_vector(sizeof(pos_t));
    if (!tmp->egg_vector) {
        perror("init_vector");
        return false;
    }
    tmp->egg_vector = push_back_vector(tmp->egg_vector, &pos);
    if (!tmp->egg_vector) {
        perror("push_back_vector");
        return false;
    }
    return true;
}

static bool init_team(server_t *server, arguments_t const *args, size_t index)
{
    team_infos_t tmp = {.current_clients = 0, .egg_vector = NULL};

    tmp.name = strdup(args->name_vector[index]);
    if (!tmp.name) {
        return false;
    }
    if (!init_eggs(server, &tmp)) {
        return false;
    }
    tmp.max_clients = args->client_number;
    server->team_infos = push_back_vector(server->team_infos, &tmp);
    if (!server->team_infos) {
        return false;
    }
    return true;
}

static bool init_teams(server_t *server, arguments_t const *args)
{
    server->team_infos = init_vector_length(sizeof(team_infos_t),
        vector_size(args->name_vector));
    if (!server->team_infos) {
        perror("init_vector_length");
        return false;
    }

    for (size_t i = 0; i < vector_size(args->name_vector); i++) {
        if (!init_team(server, args, i)) {
            return false;
        }
    }
    return true;
}

static bool init_clients(server_t *server, const arguments_t *args)
{
    server->server = init_vector_length(
        sizeof(struct pollfd),
        (args->client_number * vector_size(server->team_infos)) + 1
    );
    if (!server->server) {
        perror("init_vector_lenght");
        return false;
    }
    server->clients = server->server + 1;
    server->client_infos = init_vector_length(
        sizeof(client_infos_t),
        (args->client_number * vector_size(server->team_infos)) + 1
    );
    if (!server->client_infos) {
        perror("init_vector_lenght");
        return false;
    }
    return true;
}

static bool listen_server(server_t *server)
{
    if (listen(server->server->fd, MAX_QUEUE) == -1) {
            perror("listen");
            return false;
    }
    return 84;
}

bool init_server(server_t *server, const arguments_t *args)
{
    server->frequency = args->frequency;
    server->evolution_counter = 1;
    return (
        init_map(server, args) &&
        init_teams(server, args) &&
        init_clients(server, args) &&
        bind_server(server, args) &&
        listen_server(server)
    );
}
