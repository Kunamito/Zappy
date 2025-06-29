/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <stdbool.h>
#include <stdlib.h>
#include "arguments.h"
#include "getters.h"
#include "server.h"
#include "vector.h"

static bool check_team_levels(server_t *server, size_t team_id)
{
    size_t count = 0;

    for (size_t i = 0; i < vector_size(server->client_infos); i++) {
        if (client_infos(server, i)->type != PLAYER ||
        (size_t)client_infos(server, i)->team_id != team_id) {
            continue;
        }
        count += game_infos(server, i)->level == 7;
    }
    return count >= 6;
}

static bool is_game_finished(server_t *server)
{
    for (size_t i = 0; i < vector_size(server->team_infos); i++) {
        if (check_team_levels(server, i)) {
            return true;
        }
    }
    return false;
}

static bool start_server_loop(server_t *server)
{
    while (!is_game_finished(server) && !sigint_handler(false)) {
        if (!check_clients(server)) {
            return false;
        }
        if (!simulate(server)) {
            return false;
        }
    }
    return true;
}

void free_str(char **s)
{
    free(*s);
}

bool start_server(arguments_t const *args)
{
    server_t server = {0};

    if (!init_server(&server, args)) {
        close_server(&server);
        return false;
    }
    free_vector(args->name_vector, (void (*)(void *))free_str);
    if (!start_server_loop(&server)) {
        close_server(&server);
        return false;
    }
    close_server(&server);
    return true;
}
