/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** zappy
*/

#include "zappy.h"
#include <unistd.h>
#include "arguments.h"
#include "utils.h"

int zappy(char const *const *argv) {
    arguments_t args = {0};

    if (!fill_default(&args)) {
        return 84;
    }
    if (!fill_args(&args, argv)) {
        dprintf(STDERR_FILENO, "%s\n", HELP_STRING);
        return 84;
    }
    // if (!start_server(args)) {
    //     return 84;
    // }
    return 0;
}
