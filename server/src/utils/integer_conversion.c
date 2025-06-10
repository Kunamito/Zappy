/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** integer_conversion
*/

#include <stdio.h>
#include <stdlib.h>

ssize_t get_positive_integer(char const *const str)
{
    long nb = 0;
    char *check = NULL;

    nb = strtol(str, &check, 10);
    if (*check != '\0' || nb < 0) {
        return -1;
    }
    return nb;
}

double get_positive_double(char const *const str)
{
    double nb = 0;
    char *check = NULL;

    nb = strtod(str, &check);
    if (*check != '\0' || nb < 0) {
        return -1.;
    }
    return nb;
}
