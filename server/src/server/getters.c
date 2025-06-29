/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <uuid/uuid.h>
#include <string.h>
#include "game_infos.h"
#include "server.h"
#include "vector.h"

client_infos_t *client_infos(server_t const *server, size_t index)
{
    return &server->client_infos[index];
}

game_infos_t *game_infos(server_t const *server, size_t index)
{
    return client_infos(server, index)->game_info;
}

client_infos_t *client_infos_id(server_t const *server, char const *id)
{
    for (size_t i = 0; i < vector_size(server->client_infos); i++) {
        if (strncmp(id, server->client_infos[i].id, UUID_STR_LEN) == 0) {
            return client_infos(server, i);
        }
    }
    return NULL;
}

game_infos_t *game_infos_id(server_t const *server, char const *id)
{
    for (size_t i = 0; i < vector_size(server->client_infos); i++) {
        if (strncmp(id, server->client_infos[i].id, UUID_STR_LEN) == 0) {
            return game_infos(server, i);
        }
    }
    return NULL;
}
