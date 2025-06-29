/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** uuid handling
*/

#include <uuid/uuid.h>

void generate_uuid(char *buffer)
{
    uuid_t uuid_int;

    uuid_generate_random(uuid_int);
    uuid_unparse(uuid_int, buffer);
}
