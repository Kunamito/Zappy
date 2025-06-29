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
    #include "game_infos.h"
    #include "map.h"
    #include "queries/awaiting_commands.h"

    #define BUFFER_SIZE 4096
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
    game_infos_t *game_info;
    client_type_t type;
    buffer_t buffer_handler;
    ssize_t team_id;
    char id[UUID_STR_LEN];
    awaiting_command_t awaiting_command;
    command_queue_t *to_send;
    command_queue_t *to_execute;
}client_infos_t;

typedef struct egg_s {
    pos_t pos;
    char id[UUID_STR_LEN];
} egg_t;

typedef struct team_infos_s {
    char *name;
    size_t current_clients;
    egg_t *egg_vector;
    size_t max_clients;
}team_infos_t;

typedef struct server_s {
    map_t map;
    struct pollfd *server;
    struct pollfd *clients;
    client_infos_t *client_infos;
    team_infos_t *team_infos;
    size_t now;
    double frequency;
    size_t evolution_counter;
}server_t;

bool init_server(server_t *, arguments_t const *);
bool init_map(server_t *, arguments_t const *);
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

bool sigint_handler(bool set);

void close_server(server_t *server);

#endif
