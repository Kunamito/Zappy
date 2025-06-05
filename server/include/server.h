/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#ifndef SERVER_H
    #define SERVER_H

    #include <sys/poll.h>
    #include <unistd.h>
    #include <uuid/uuid.h>
    #include "arguments.h"
    #define BUFFER_SIZE 4096
    #define READ_ERROR ((void *)-1)
    #define MAX_QUEUE 100

typedef enum client_type_t_s {
    GRAPHICAL = 0,
    PLAYER = 1,
    UNKNOW = 2
}client_type_t;


typedef struct buffer_s {
    char buffer[BUFFER_SIZE];
    size_t read;
    size_t write;
}buffer_t;

typedef struct command_queue_s {
    struct command_queue_s *next;
    char *command;
}command_queue_t;

typedef struct client_infos_s {
    client_type_t type;
    buffer_t buffer_handler;
    ssize_t team_id;
    char id[UUID_STR_LEN];
    command_queue_t *to_send;
    command_queue_t *to_execute;
}client_infos_t;

typedef struct team_infos_s {
    char *name;
    size_t current_clients;
    size_t current_max_clients;
    size_t max_clients;
}team_infos_t;

typedef struct server_s {
    struct pollfd *server;
    struct pollfd *clients;
    client_infos_t *client_infos;
    team_infos_t *team_infos;
}server_t;

bool init_server(server_t *, arguments_t const *);
bool bind_server(server_t *, arguments_t const *);

void free_str(char **);

bool check_clients(server_t *server);
bool connect_client(server_t *server);

bool simulate(server_t *server);

void close_fd(struct pollfd *s);
void free_client_infos(client_infos_t *s);
void free_team_infos(team_infos_t *s);
void exterminate_client_from_universer_surface_and_beyond(
    server_t *server, size_t index);

void close_server(server_t *server);

#endif
