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
#include "getters.h"

bool send_string(command_queue_t **queue, char const *message)
{
    command_queue_t *tmp = calloc(1, sizeof(command_queue_t));

    if (!tmp) {
        perror("calloc");
        return false;
    }
    tmp->command = strdup(message);
    if (!tmp->command) {
        perror("strdup");
        return false;
    }
    ll_push_back(queue, tmp);
    return true;
}

bool send_ko(server_t *server, size_t index, char const *)
{
    return send_string(&client_infos(server, index)->to_send, "ko\n");
}

bool send_ok(server_t *server, size_t index)
{
    return send_string(&client_infos(server, index)->to_send, "ok\n");
}
