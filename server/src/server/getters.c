/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include "game_infos.h"
#include "server.h"

client_infos_t *client_infos(server_t const *server, size_t index)
{
    return &server->client_infos[index];
}

game_infos_t *game_infos(server_t const *server, size_t index)
{
    return client_infos(server, index)->game_info;
}
