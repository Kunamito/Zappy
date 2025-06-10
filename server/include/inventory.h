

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

typedef struct density_s {
    ressource_t ressource;
    double density;
}density_t;

static const density_t DENSITY_TAB[] = {
    {FOOD, 0.5},
    {LINEMATE, 0.3},
    {DERAUMERE, 0.15},
    {SIBUR, 0.1},
    {MENDIANE, 0.1},
    {PHIRAS, 0.08},
    {THYSTAME, 0.05},
};

    #define _NB_RESSOURCE (sizeof(DENSITY_TAB) / sizeof(density_t))
static const size_t NB_RESSOURCE = _NB_RESSOURCE;

typedef struct inventory_s {
    ressource_t ressource;
    size_t nb;
}inventory_t;

#endif
