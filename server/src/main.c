/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** main
*/

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "utils.h"
#include "zappy.h"

int main(int argc, char const *const *argv)
{
    if (argc == 2 && strcmp(argv[1], "-h") == 0) {
        dprintf(STDIN_FILENO, "%s\n", HELP_STRING);
        return 0;
    }
    return zappy(argv + 1);
}
