/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** utils
*/

#ifndef UTILS_H
    #define UTILS_H

    #include <stdio.h>

static char const *const HELP_STRING =
"USAGE: ./zappy_server -c clientsNb -n name1 name2 ... [OPTIONS]\n"
    "\tOPTIONS:\n"
    "\t-p port: positive integer\n"
    "\t-x width: positive integer\n"
    "\t-y height\n"
    "\t-f freq";

ssize_t get_positive_integer(char const *const str);
double get_positive_double(char const *const str);
void generate_uuid(char *buffer);

#endif
