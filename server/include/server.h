/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#ifndef SERVER_H
    #define SERVER_H

    #include <sys/poll.h>
#include "arguments.h"

typedef enum client_type_s {
    GRAPHICAL = 0,
    PLAYER = 1,
    UNKNOW = 2,
}client_type;

typedef struct client_infos_s {
    client_type type;
}client_infos_t;

typedef struct server_s {
    struct pollfd *server;
    struct pollfd *clients;
    client_infos_t *client_infos;
}server_t;

bool init_server(server_t *, arguments_t const *);
bool bind_server(server_t *, arguments_t const *);
bool start_loby(server_t *, arguments_t const *);

void close_server(server_t *server);

#endif
