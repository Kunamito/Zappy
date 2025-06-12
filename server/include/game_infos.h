/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** game infos
*/

#ifndef GAME_INFOS_H
    #define GAME_INFOS_H

    #include <stdbool.h>
    #include <stddef.h>
    #include <stdint.h>
    #include "inventory.h"

typedef enum direction_e {
    RIGHT = 0,
    UP = 1,
    LEFT = 2,
    DOWN = 3,
}direction_t;

static const size_t NB_DIRECTION = 4;

typedef struct move_infos_s {
    int8_t x;
    int8_t y;
}move_infos_t;

static const move_infos_t MOVEMENT_TAB[] = {
    [RIGHT] = {1, 0},
    [DOWN] = {0, 1},
    [LEFT] = {-1, 0},
    [UP] = {0, -1},
};

typedef struct pos_s {
    size_t x;
    size_t y;
}pos_t;

typedef struct game_infos_s {
    size_t inventory[_NB_RESSOURCE];
    size_t die_time;
    direction_t direction;
    pos_t pos;
    size_t level;
    bool dead;
    size_t evo_id;
}game_infos_t;


#endif
