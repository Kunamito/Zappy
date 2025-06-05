/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <string.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include "server.h"
#include "vector.h"

static bool init_teams(server_t *server, const arguments_t *args)
{
    team_infos_t tmp = {.current_clients = 0, .current_max_clients = 1};

    server->team_infos = init_vector_length(sizeof(team_infos_t),
        vector_size(args->name_vector));
    if (!server->team_infos) {
        perror("init_vector_length");
        return false;
    }
    for (size_t i = 0; i < vector_size(args->name_vector); i++) {
        tmp.name = strdup(args->name_vector[i]);
        if (!tmp.name)
            return false;
        tmp.max_clients = args->client_number;
        server->team_infos = push_back_vector(server->team_infos, &tmp);
        if (!server->team_infos)
            return false;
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
    return (
        init_teams(server, args) &&
        init_clients(server, args) &&
        bind_server(server, args) &&
        listen_server(server)
    );
}
