/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** game infos
*/

#ifndef GETTERS_H
    #define GETTERS_H

    #include "server.h"

client_infos_t *client_infos(server_t const *server, size_t index);
game_infos_t *game_infos(server_t const *server, size_t index);
client_infos_t *client_infos_id(server_t const *server, char const *id);
client_infos_t *game_infos_id(server_t const *server, char const *id);

#endif
