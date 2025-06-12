/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <stdlib.h>
#include <sys/poll.h>
#include <unistd.h>
#include "linked_lists.h"
#include "map.h"
#include "server.h"
#include "vector.h"

void close_fd(struct pollfd *s)
{
    if (s->fd != -1)
        close(s->fd);
}

static void free_node(command_queue_t *s)
{
    free(s->command);
}

void free_client_infos(client_infos_t *s)
{
    ll_free(s->to_execute, (void (*)(void *))free_node);
    ll_free(s->to_send, (void (*)(void *))free_node);
    if (s->game_info)
        free(s->game_info);
}

void free_team_infos(team_infos_t *s)
{
    if (s->name)
        free(s->name);
    if (s->egg_vector)
        free_vector(s->egg_vector, NULL);
}

static void free_map(map_t *map)
{
    if (!map->map)
        return;
    for (size_t i = 0; i < map->size.y; i++) {
        free(map->map[i]);
    }
    free(map->map);
}

void close_server(server_t *server)
{
    if (server->server)
        free_vector(server->server, (void (*)(void *))close_fd);
    if (server->client_infos)
        free_vector(server->client_infos, (void (*)(void *))free_client_infos);
    if (server->team_infos)
        free_vector(server->team_infos, (void (*)(void *))free_team_infos);
    free_map(&server->map);
}
