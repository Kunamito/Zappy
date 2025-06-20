/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** vector math
*/

#ifndef MATH_VECTOR_H
    #define MATH_VECTOR_H

    #include <stddef.h>
    #include "game_infos.h"

typedef struct math_vector_s {
    double x;
    double y;
}math_vector_t;

typedef struct coord_s {
    int x;
    int y;
}coord_t;

typedef struct broadcast_subjects_s {
    pos_t const *emmitter;
    pos_t const *receiver;
}broadcast_subjects_t;

static const coord_t TILE_TAB[] = {
    [0] = {1, 0},
    [1] = {1, -1},
    [2] = {0, -1},
    [3] = {-1, -1},
    [4] = {-1, 0},
    [5] = {-1, 1},
    [6] = {0, 1},
    [7] = {1, 1},
};

static const size_t TILE_TAB_SIZE = sizeof(TILE_TAB) / sizeof(coord_t);

#endif
