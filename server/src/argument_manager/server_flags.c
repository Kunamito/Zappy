/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** map arguments
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arguments.h"
#include "utils.h"
#include "vector.h"

bool get_client_number(arguments_t *args, char const *const **const argv)
{
    ssize_t nb = get_positive_integer(**argv);

    if (nb == -1) {
        dprintf(2, "-n flag should only get a positive integer\n");
        return false;
    }
    args->client_number = nb;
    *argv += 1;
    return true;
}

bool set_client_names(arguments_t *args, char const *const **const argv)
{
    char *tmp = NULL;

    if (strcmp(**argv, "GRAPHIC") == 0) {
        dprintf(STDERR_FILENO,
            "GRAPHIC team is reserved for gui clients: skipping.\n");
        return true;
    }
    tmp = strdup(**argv);
    if (!tmp) {
        perror("strdup");
        return false;
    }
    args->name_vector = push_back_vector(args->name_vector, &tmp);
    if (!args->name_vector) {
        perror("push_back_vector");
        return false;
    }
    return true;
}

bool get_client_names(arguments_t *args, char const *const **const argv)
{
    while (**argv && ***argv != '-') {
        if (!set_client_names(args, argv)) {
            return false;
        }
        *argv += 1;
    }
    return true;
}

bool get_port(arguments_t *args, char const *const **const argv)
{
    ssize_t nb = get_positive_integer(**argv);

    if (nb == -1) {
        dprintf(2, "-n flag should only get a positive integer\n");
        return false;
    }
    args->port = nb;
    *argv += 1;
    return true;
}

bool get_frequency(arguments_t *args, char const *const **const argv)
{
    double nb = get_positive_double(**argv);

    if (nb <= 0) {
        dprintf(2, "-n flag should only get a strict positive integer\n");
        return false;
    }
    args->frequency = nb;
    *argv += 1;
    return true;
}
