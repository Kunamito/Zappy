/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** game infos
*/

#ifndef INVENTORY_H
    #define INVENTORY_H

    #include <stddef.h>
typedef enum ressource_e {
    FOOD = 0,
    LINEMATE = 1,
    DERAUMERE = 2,
    SIBUR = 3,
    MENDIANE = 4,
    PHIRAS = 5,
    THYSTAME = 6,
}ressource_t;

static const double DENSITY_TAB[] = {
    [FOOD] = 0.5,
    [LINEMATE] = 0.3,
    [DERAUMERE] = 0.15,
    [SIBUR] = 0.1,
    [MENDIANE] = 0.1,
    [PHIRAS] = 0.08,
    [THYSTAME] = 0.05,
};

    #define _NB_RESSOURCE (sizeof(DENSITY_TAB) / sizeof(double))
static const size_t NB_RESSOURCE = _NB_RESSOURCE;

#endif
