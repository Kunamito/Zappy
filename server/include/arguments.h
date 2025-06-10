/*
** EPITECH PROJECT, 2024
** include
** File description:
** arguments
*/

#ifndef ARGS_H
    #define ARGS_H

    #include <stdbool.h>
    #include <stddef.h>
    #include <stdio.h>

typedef struct arguments_s {
    char **name_vector;
    double frequency;
    size_t port;
    size_t width;
    size_t height;
    ssize_t client_number;
}arguments_t;

typedef struct flag_s {
    char const *const flag;
    bool (*function)(arguments_t *, char const *const **const);
}flag_t;

bool get_client_number(arguments_t *, char const *const **const argv);
bool get_client_names(arguments_t *, char const *const **const argv);
bool get_map_width(arguments_t *, char const *const **const argv);
bool get_map_height(arguments_t *, char const *const **const argv);
bool get_port(arguments_t *, char const *const **const argv);
bool get_frequency(arguments_t *, char const *const **const argv);

static const flag_t FLAG_TAB[] = {
    {"-c", get_client_number},
    {"-n", get_client_names},
    {"-x", get_map_width},
    {"-y", get_map_height},
    {"-p", get_port},
    {"-f", get_frequency},
};

static const size_t FLAG_NB = sizeof(FLAG_TAB) / sizeof(flag_t);

bool fill_default(arguments_t *);
bool fill_args(arguments_t *, char const *const *);

#endif
