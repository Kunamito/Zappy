/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <stdbool.h>
#include <stdlib.h>
#include "arguments.h"
#include "server.h"
#include "vector.h"

static bool is_game_finished(server_t *server)
{
    (void)server;
    return false;
}

static bool start_server_loop(server_t *server)
{
    while (!is_game_finished(server)) {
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
