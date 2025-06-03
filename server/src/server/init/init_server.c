/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <sys/poll.h>
#include "server.h"
#include "vector.h"

bool init_server(server_t *server, const arguments_t *args)
{
    server->server = init_vector_length(
        sizeof(struct pollfd), args->client_number + 1);
    if (!server->server) {
        perror("init_vector_lenght");
        return false;
    }
    server->clients = server->server + 1;
    server->client_infos = init_vector_length(
        sizeof(client_infos_t), args->client_number);
    if (!server->client_infos) {
        perror("init_vector_lenght");
        return false;
    }
    return bind_server(server, args);
}
