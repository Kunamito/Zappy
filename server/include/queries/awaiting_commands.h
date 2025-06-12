/*
** EPITECH PROJECT, 2024
** include
** File description:
** commands
*/

#ifndef AWAITED_COMMANDS_H
    #define AWAITED_COMMANDS_H

    #include <stdbool.h>
    #include <stddef.h>

typedef struct awaiting_command_s {
    size_t timer;
    char const *args;
    bool (*command)(void *, size_t, char const *args);
}awaiting_command_t;

#endif
