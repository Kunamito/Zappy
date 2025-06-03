/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <sys/poll.h>
#include <unistd.h>
#include "server.h"
#include "vector.h"

static void close_fd(struct pollfd *s)
{
    close(s->fd);
}

static void free_client_infos(client_infos_t *s)
{
    (void)s;
}

void close_server(server_t *server)
{
    free_vector(server->server, close_fd);
    free_vector(server->client_infos, free_client_infos);
}
