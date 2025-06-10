/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** game infos
*/

#ifndef GAME_INFOS_H
#define GAME_INFOS_H

#include <stddef.h>
#include <stdint.h>
#include "inventory.h"

typedef enum direction_e {
    RIGHT = 0,
    DOWN = 1,
    LEFT = 2,
    UP = 3,
}direction_t;

static const size_t NB_DIRECTION = 4;

typedef struct move_infos_s {
    direction_t dir;
    uint8_t x;
    uint8_t y;
}move_infos_t;

static const move_infos_t MOVEMENT_TAB[] = {
    {RIGHT, 1, 0},
    {DOWN, 0, 1},
    {LEFT, -1, 0},
    {UP, 0, -1},
};

typedef struct pos_s {
    size_t x;
    size_t y;
}pos_t;

typedef struct game_infos_s {
    inventory_t inventory[_NB_RESSOURCE];
    direction_t direction;
    pos_t pos;
    size_t level;

}game_infos_t;


#endif
