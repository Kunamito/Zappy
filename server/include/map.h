/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** map
*/

#ifndef MAP_H
    #define MAP_H

    #include <stddef.h>
    #include "game_infos.h"
    #include "inventory.h"

typedef pos_t map_size_t;

typedef struct tile_infos_s {
    size_t nb_player;
    size_t inventory[_NB_RESSOURCE];
}tile_infos_t;

typedef struct map_s {
    map_size_t size;
    tile_infos_t **map;
    size_t global_map_inventory[_NB_RESSOURCE];
    size_t timer;
}map_t;

void place_ressources(map_t *map);
void set_ressource(map_t *map,
    ressource_t ressource, pos_t const *pos, int change);

#endif
