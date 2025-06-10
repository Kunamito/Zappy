/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#ifndef QUERRY_H
    #define QUERRY_H
    #include <stdbool.h>
    #include <sys/poll.h>
    #include "server.h"

typedef struct query_type_s {
    short int type;
    bool (*f)(server_t *, size_t index);
}query_type_t;

bool read_client_socket(server_t *, size_t index);
bool write_client(server_t *, size_t index);

bool remove_client(server_t *, size_t index);

static const query_type_t EVENT_MANAGER[] = {
    {POLLIN, read_client_socket},
    {POLLOUT, write_client},
    {POLLERR | POLLHUP, remove_client},
};

static const size_t NB_EVENT = sizeof(EVENT_MANAGER) / sizeof(query_type_t);

#endif
