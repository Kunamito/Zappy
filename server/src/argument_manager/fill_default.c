/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** arguments
*/

#include <stdio.h>
#include "arguments.h"
#include "vector.h"

bool fill_default(arguments_t *args)
{
    args->name_vector = init_vector(sizeof(char *));
    if (!args->name_vector) {
        perror("init vector");
        return false;
    }
    args->client_number = -1;
    args->frequency = 100;
    args->height = 10;
    args->width = 10;
    args->port = 4242;
    return true;
}
