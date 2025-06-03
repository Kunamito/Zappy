/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <stdbool.h>
#include "arguments.h"
#include "server.h"

bool start_server(arguments_t const *args)
{
    server_t server = {0};

    if (!init_server(&server, args)) {
        return false;
    }
    if (!start_loby(&server, args)) {
        return false;
    }
    close_server(&server);
    return true;
}
