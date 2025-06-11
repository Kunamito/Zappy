/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** arguments
*/

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "arguments.h"
#include "vector.h"

static bool check_flag(arguments_t *args, char const *const **const argv)
{
    for (size_t i = 0; i < FLAG_NB; i++) {
        if (strcmp(**argv, FLAG_TAB[i].flag) == 0) {
            if (!*(*argv + 1)) {
                (void)dprintf(STDERR_FILENO,
                    "error parsing argument, empty flag: %s\n", **argv);
                return false;
            }
            *argv += 1;
            return FLAG_TAB[i].function(args, argv);
        }
    }
    (void)dprintf(STDERR_FILENO,
        "error parsing argument, unknow flag: %s\n", **argv);
    return false;
}

static bool check_args(arguments_t const *const args)
{
    if (vector_size(args->name_vector) == 0) {
        (void)dprintf(STDERR_FILENO,
            "error parsing argument: no client name specified\n");
        return false;
    }
    if (args->client_number == -1) {
        (void)dprintf(STDERR_FILENO,
            "error parsing argument: no client number specified\n");
        return false;
    }
    return true;
}

bool fill_args(arguments_t *args, char const *const *argv)
{
    while (*argv) {
        if (!check_flag(args, &argv)) {
            return false;
        }
    }
    return check_args(args);
}
