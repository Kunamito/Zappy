/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** init map
*/

#include <stdio.h>
#include <stdlib.h>
#include "arguments.h"
#include "game_infos.h"
#include "inventory.h"
#include "map.h"
#include "server.h"

void set_ressource(map_t *map,
    ressource_t ressource, pos_t const *pos, int change)
{
    if (((int)(map->map[pos->y][pos->x].inventory[ressource]) +
        change) >= 0) {
        map->map[pos->y][pos->x].inventory[ressource] += change;
        map->global_map_inventory[ressource] += change;
    }
}

static void place_ressource(map_t *map, size_t ressource_index)
{
    pos_t poses = {
        .x = rand() % map->size.x,
        .y = rand() % map->size.y,
    };

    for (size_t index = 0;
        map->global_map_inventory[ressource_index] <
        (map->size.x * map->size.y * DENSITY_TAB[ressource_index]);
        index++) {
        poses.y = (index / map->size.x) % map->size.y;
        poses.x = index % map->size.x;
        if ((rand() % 100) <= (DENSITY_TAB[ressource_index] * 100)) {
            set_ressource(map, ressource_index, &poses, 1);
        }
    }
}

void place_ressources(map_t *map)
{
    for (size_t i = 0; i < NB_RESSOURCE; i++) {
        place_ressource(map, i);
    }
}

bool init_map(server_t *server, arguments_t const *args)
{
    server->map.size.x = args->width;
    server->map.size.y = args->height;
    server->map.map = calloc(args->height, sizeof(tile_infos_t *));
    if (!server->map.map) {
        perror("calloc");
        return false;
    }
    for (size_t i = 0; i < args->height; i++) {
        server->map.map[i] = calloc(args->width, sizeof(tile_infos_t));
        if (!server->map.map[i]) {
            perror("calloc");
            return false;
        }
    }
    place_ressources(&server->map);
    return true;
}
