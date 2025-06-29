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
#include <signal.h>
#include "arguments.h"
#include "map.h"
#include "server.h"
#include "utils.h"
#include "vector.h"
#include "game_infos.h"

/**
 * Updates guis.
 */
static egg_t *init_egg(egg_t *egg_vector, map_size_t const *map_size)
{
    pos_t pos = {.x = (rand() % map_size->x), .y = (rand() % map_size->y)};
    egg_t egg = {0};

    generate_uuid(egg.id);
    egg.pos = pos;
    return push_back_vector(egg_vector, &egg);
}

static bool init_eggs(
    server_t *server, team_infos_t *tmp, arguments_t const *args)
{
    tmp->egg_vector = init_vector(sizeof(egg_t));
    if (!tmp->egg_vector) {
        perror("init_vector");
        return false;
    }
    for (ssize_t i = 0; i < args->client_number; i++) {
        tmp->egg_vector = init_egg(tmp->egg_vector, &server->map.size);
        if (!tmp->egg_vector) {
            perror("push_back_vector");
            return false;
        }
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
    if (!init_eggs(server, &tmp, args)) {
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
    server->team_infos = init_vector_length(
        sizeof(team_infos_t), vector_size(args->name_vector));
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
    server->server = init_vector_length(sizeof(struct pollfd),
        (args->client_number * vector_size(server->team_infos)) + 1);
    if (!server->server) {
        perror("init_vector_lenght");
        return false;
    }
    server->clients = server->server + 1;
    server->client_infos = init_vector_length(sizeof(client_infos_t),
        (args->client_number * vector_size(server->team_infos)) + 1);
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

static void handler(int)
{
    sigint_handler(true);
}

void sig_pipe_handler(int) {
    printf("Caught SIGPIPE\n");
}

static bool signal_handling(void)
{
    struct sigaction sa;
    struct sigaction sa_pipe;

    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sa_pipe.sa_handler = sig_pipe_handler;
    sigemptyset(&sa_pipe.sa_mask);
    sa_pipe.sa_flags = SA_RESTART;
    return (sigaction(SIGINT, &sa, NULL) != -1) ||
        (sigaction(SIGPIPE, &sa_pipe, NULL) == -1);
}

bool init_server(server_t *server, const arguments_t *args)
{
    server->frequency = args->frequency;
    server->evolution_counter = 1;
    return (init_map(server, args) && init_teams(server, args)
        && init_clients(server, args) && bind_server(server, args)
        && listen_server(server) && signal_handling());
}
