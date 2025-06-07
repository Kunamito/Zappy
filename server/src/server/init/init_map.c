/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** init map
*/

#include <stdio.h>
#include <stdlib.h>
#include "arguments.h"
#include "inventory.h"
#include "map.h"
#include "server.h"

static void init_base_ressources(size_t *ressources, map_size_t *size)
{
    for (size_t i = 0; i < NB_RESSOURCE; i++) {
        ressources[i] = size->x * size->y * DENSITY_TAB[i].density;
    }
}

static void place_ressource(map_t *map, size_t *nbs, size_t ressource_index)
{
    size_t x = 0;
    size_t y = 0;

    for (size_t index = 0; nbs[ressource_index] > 0; index++) {
        y = (index / map->size.x) % map->size.y;
        x = index % map->size.x;
        if ((rand() % 100) <= (DENSITY_TAB[ressource_index].density * 100)) {
            nbs[ressource_index]--;
            map->map[y][x].inventory[ressource_index].nb += 1;
        }
    }
}

static void init_ressources(map_t *map)
{
    size_t base_ressources[_NB_RESSOURCE] = {0};

    init_base_ressources(base_ressources, &map->size);
    for (size_t i = 0; i < NB_RESSOURCE; i++) {
        place_ressource(map, base_ressources, i);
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
    init_ressources(&server->map);
    return true;
}
