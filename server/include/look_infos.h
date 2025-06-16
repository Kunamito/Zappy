/*
** EPITECH PROJECT, 2024
** include
** File description:
** linked lists
*/

#ifndef LOOK_INFOS_H
    #define LOOK_INFOS_H

    #include "game_infos.h"
    #include "server.h"

typedef struct look_infos_s {
    server_t *server;
    size_t index;
    size_t depth;
    pos_t *current_pos;
    move_infos_t const *dir;
}look_infos_t;

#endif
