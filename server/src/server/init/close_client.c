/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <unistd.h>
#include "game_infos.h"
#include "inventory.h"
#include "map.h"
#include "server.h"
#include "vector.h"

static void drop_items(server_t *server, size_t index)
{
    pos_t const *pos = &server->client_infos[index].game_info->pos;

    for (size_t i = 0; i < NB_RESSOURCE; i++) {
        set_ressource(&server->map, i, pos,
            server->client_infos[index].game_info->inventory[i]);
    }
}

void exterminate_client_from_universer_surface_and_beyond(
    server_t *server, size_t index)
{
    printf("close: %ld\n", index);
    if (server->client_infos[index].type == PLAYER) {
        drop_items(server, index);
    }
    if (server->client_infos[index].team_id != -1) {
        server->team_infos
            [server->client_infos[index].team_id].current_clients -= 1;
    }
    pop_index_vector(server->client_infos,
        index, (void (*)(void *))free_client_infos);
    pop_index_vector(server->server,
        index + 1, (void (*)(void *))close_fd);
}
