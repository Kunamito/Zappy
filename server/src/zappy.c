/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** zappy
*/

#include "zappy.h"
#include <stdlib.h>
#include <unistd.h>
#include "arguments.h"
#include "server.h"
#include "utils.h"
#include "vector.h"

int zappy(char const *const *argv)
{
    arguments_t args = {0};

    srand(time(NULL));
    if (!fill_default(&args)) {
        free_vector(args.name_vector, (void (*)(void *))free_str);
        return 84;
    }
    if (!fill_args(&args, argv)) {
        dprintf(STDERR_FILENO, "%s\n", HELP_STRING);
        free_vector(args.name_vector, (void (*)(void *))free_str);
        return 84;
    }
    if (!start_server(&args)) {
        return 84;
    }
    return 0;
}
