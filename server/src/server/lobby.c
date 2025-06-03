/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server lobby
*/

#include <string.h>
#include <sys/poll.h>
#include "arguments.h"
#include "server.h"
#include "vector.h"

static bool handle_client(server_t *server, size_t index, arguments_t const *args)
{

}

static bool handle_clients_events(int nb_activity, server_t *server, arguments_t const *args)
{
    for (size_t i = 0; nb_activity > 0 &&
        i < (vector_size(server->server) - 1); i++) {
        if (!(server->clients[i].revents & server->clients[i].events)) {
            continue;
        }
        if (!handle_client(server, i, args)) {
            return false;
        }
    }
    return true;
}

static bool check_clients(
    server_t *server, arguments_t const *args)
{
    int nb_activity = poll(server->server, (vector_size(server->server)), -1);

    if (nb_activity == -1) {
        perror("poll");
        return false;
    }
    if (server->server->revents & server->server->events) {
        if (!connect_client(server)) {
            return false;
        }
        nb_activity -= 1;
    }
    handle_clients_events(nb_activity, server, args);
    return true;
}

bool is_loby_full(server_t const *server, size_t nb_client)
{
    size_t count = 0;

    for (size_t i = 0; i < vector_size(server->client_infos); i++)
        count += (server->client_infos[i].type == PLAYER);
    return count >= nb_client;
}

bool start_loby(server_t *server, arguments_t const *args)
{
    while (!is_loby_full(server, args->client_number)) {
        if (!check_clients(server, args)) {
            return false;
        }
    }
    return true;
}
