/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <stdlib.h>
#include <sys/poll.h>
#include <unistd.h>
#include "server.h"
#include "vector.h"

void close_fd(struct pollfd *s)
{
    if (s->fd != -1)
        close(s->fd);
}

void free_client_infos(client_infos_t *s)
{
    (void)s;
}

void free_team_infos(team_infos_t *s)
{
    if (s->name)
        free(s->name);
}

void close_server(server_t *server)
{
    if (server->server)
        free_vector(server->server, (void (*)(void *))close_fd);
    if (server->client_infos)
        free_vector(server->client_infos, (void (*)(void *))free_client_infos);
    if (server->team_infos)
        free_vector(server->team_infos, (void (*)(void *))free_team_infos);
}
