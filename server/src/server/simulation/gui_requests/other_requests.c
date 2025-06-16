/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** infos
*/

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "queries/commands.h"
#include "server.h"
#include "vector.h"
#include "getters.h"


bool team_names(server_t *server, size_t index, char const *)
{
    char buffer[1024] = {0};

    for (size_t i = 0; i < vector_size(server->team_infos); ++i) {
        snprintf(buffer, 127, "tna %s\n", server->team_infos[i].name);
    }
    return send_string(&client_infos(server, index)->to_send, buffer);
}

bool time_unit_get(server_t *server, size_t index, char const *)
{
    char buffer[128] = {0};

    snprintf(buffer, 127, "sgt %f\n", server->frequency);
    return send_string(&client_infos(server, index)->to_send, buffer);
}

bool time_unit_set(server_t *server, size_t index, char const *command)
{
    char buffer[128] = {0};
    double t = 0;
    int e = sscanf(command, "%lf", &t);

    if (e == EOF) {
        return send_string(&client_infos(server, index)->to_send, "suc\n");
    }
    server->frequency = t;
    snprintf(buffer, 127, "sst %f\n", server->frequency);
    return send_string(&client_infos(server, index)->to_send, buffer);
}
