/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <unistd.h>
#include "server.h"
#include "vector.h"

void exterminate_client_from_universer_surface_and_beyond(
    server_t *server, size_t index)
{
    printf("close: %ld\n", index);
    if (server->client_infos[index].team_id != -1) {
        server->team_infos
            [server->client_infos[index].team_id].current_clients -= 1;
    }
    pop_index_vector(server->client_infos,
        index, (void (*)(void *))free_client_infos);
    pop_index_vector(server->server,
        index + 1, (void (*)(void *))close_fd);
}
