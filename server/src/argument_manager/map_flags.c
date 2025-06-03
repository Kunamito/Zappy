/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** map arguments
*/

#include <stdio.h>
#include "utils.h"
#include "arguments.h"

bool get_map_height(arguments_t *args, char const *const **const argv)
{
    ssize_t nb = get_positive_integer(**argv);

    if (nb == -1) {
        dprintf(2, "-y flag should only get a positive integer\n");
        return false;
    }
    args->height = nb;
    *argv += 1;
    return true;
}

bool get_map_width(arguments_t *args, const char *const **const argv)
{
    ssize_t nb = get_positive_integer(**argv);

    if (nb == -1) {
        dprintf(2, "-x flag should only get a positive integer\n");
        return false;
    }
    args->width = nb;
    *argv += 1;
    return true;
}
