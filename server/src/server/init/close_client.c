/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <unistd.h>
#include "getters.h"
#include "inventory.h"
#include "map.h"
#include "queries/commands.h"
#include "server.h"
#include "vector.h"
#include "game_infos.h"

static void drop_items(server_t *server, size_t index)
{
    pos_t const *pos = &game_infos(server, index)->pos;

    for (size_t i = 0; i < NB_RESSOURCE; i++) {
        set_ressource(
            &server->map, i, pos, game_infos(server, index)->inventory[i]);
    }
}

static bool update_guis(server_t *server, size_t i)
{
    char buffer[256] = {0};

    snprintf(buffer, 255, "pex #%s\n", server->client_infos[i].id);
    return send_to_gui(server, buffer);
}

void exterminate_client_from_universer_surface_and_beyond(
    server_t *server, size_t index)
{
    printf("close: %ld\n", index);
    update_guis(server, index);
    if (client_infos(server, index)->type == PLAYER) {
        drop_items(server, index);
    }
    if (client_infos(server, index)->team_id != -1) {
        server->team_infos[client_infos(server, index)->team_id]
            .current_clients -= 1;
    }
    pop_index_vector(
        server->client_infos, index, (void (*)(void *)) free_client_infos);
    pop_index_vector(server->server, index + 1, (void (*)(void *)) close_fd);
}
