/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server handling
*/

#include <string.h>
#include <sys/poll.h>
#include "linked_lists.h"
#include "query_management.h"
#include "server.h"
#include "vector.h"

static bool handle_client(server_t *server, size_t index)
{
    for (size_t i = 0; i < NB_EVENT; i++) {
        if (
            (server->clients[index].revents &
                server->clients[index].events &
                EVENT_MANAGER[i].type) &&
            !EVENT_MANAGER[i].f(server, index)
        ) {
            exterminate_client_from_universer_surface_and_beyond(
                server, index);
        }
    }
    return true;
}

static bool handle_clients_events(int nb_activity, server_t *server)
{
    for (size_t i = 0; nb_activity > 0 &&
        i < (vector_size(server->server) - 1); i++) {
        if (!(server->clients[i].revents & server->clients[i].events)) {
            continue;
        }
        nb_activity -= 1;
        if (server->client_infos[i].type == UNKNOW &&
            !handle_client(server, i)) {
            return false;
        }
    }
    return true;
}

void watch_events(server_t *server)
{
    for (size_t i = 0; i < (vector_size(server->server) - 1); i++) {
        if (ll_size(server->client_infos[i].to_send) == 0) {
            server->clients[i].events &= ~POLLOUT;
        } else {
            server->clients[i].events |= POLLOUT;
        }
    }
}

bool check_clients(server_t *server)
{
    int nb_activity = poll(server->server, (vector_size(server->server)), 0);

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
    handle_clients_events(nb_activity, server);
    watch_events(server);
    return true;
}
