/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** simulation
*/

#include <stdlib.h>
#include <string.h>
#include "linked_lists.h"
#include "server.h"
#include "vector.h"

static bool process_infos(server_t *server, size_t index)
{
    command_queue_t *tmp = NULL;

    if (ll_size(server->client_infos[index].to_execute) > 0) {
        tmp = calloc(1, sizeof(command_queue_t));
        if (!tmp) {
            return false;
        }
        tmp->command = server->client_infos[index].to_execute->command;
        ll_push_back(&server->client_infos[index].to_send, tmp);
        ll_pop_front(&server->client_infos[index].to_execute);
    }
    return true;
}

bool simulate(server_t *server)
{
    for (size_t i = 0; i < (vector_size(server->server) - 1); i++) {
        if (!process_infos(server, i)) {
            return false;
        }
    }
    return true;
}
