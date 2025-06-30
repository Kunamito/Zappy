/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <stdbool.h>

bool sigint_handler(bool set)
{
    static bool value = false;

    if (set) {
        value = true;
    } else {
        return value;
    }
    return false;
}
