/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** game infos
*/

#ifndef INCANTATION_H
    #define INCANTATION_H

    #include <stddef.h>
    #include "inventory.h"

    #define EVO_INFOS ((_NB_RESSOURCE - 1) + 1)

static const size_t PLAYER_REQUIRED = 0;

typedef struct evolution_infos_t {
    size_t infos[EVO_INFOS];
}evolution_infos_t;

static const evolution_infos_t EVO_TAB[] = {
    [0] = {{1, 1, 0, 0, 0, 0, 0}},
    [1] = {{2, 1, 1, 1, 0, 0, 0}},
    [2] = {{2, 2, 0, 1, 0, 2, 0}},
    [3] = {{4, 1, 1, 2, 0, 1, 0}},
    [4] = {{4, 1, 2, 1, 3, 0, 0}},
    [5] = {{6, 1, 2, 3, 0, 1, 0}},
    [6] = {{6, 2, 2, 2, 2, 2, 1}},
};

static const size_t EVO_NB = sizeof(EVO_TAB) / sizeof(evolution_infos_t);

#endif
