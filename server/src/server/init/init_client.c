/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <stdlib.h>
#include <string.h>
#include <sys/poll.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <uuid/uuid.h>
#include "linked_lists.h"
#include "queries/commands.h"
#include "server.h"
#include "vector.h"

static int get_client_fd(int socket_fd)
{
    struct sockaddr_in peer_addr;
    socklen_t peer_addr_size = sizeof(peer_addr);
    int client_fd = accept(socket_fd,
        (struct sockaddr *)&peer_addr, &peer_addr_size);

    if (client_fd == -1)
        perror("accept");
    return client_fd;
}

static void generate_uuid(char *buffer)
{
    uuid_t uuid_int;

    uuid_generate_random(uuid_int);
    uuid_unparse(uuid_int, buffer);
}

static bool say_welcome(client_infos_t *client)
{
    command_queue_t *tmp = calloc(1, sizeof(command_queue_t));

    if (!tmp) {
        perror("calloc");
        return false;
    }
    tmp->command = strdup("WELCOME\n");
    if (!tmp->command) {
        perror("strdup");
        return false;
    }
    ll_push_back(&client->to_send, tmp);
    return true;
}

static bool create_infos(server_t *server)
{
    client_infos_t tmp = {
        .team_id = -1,
        .id = {},
        .buffer_handler = {},
        .type = UNKNOW,
        .game_info = NULL,
        .to_execute = NULL,
        .to_send = NULL,
    };

    if (!say_welcome(&tmp))
        return false;
    server->client_infos = push_back_vector(server->client_infos, &tmp);
    generate_uuid(tmp.id);
    if (!server->client_infos) {
        perror("push_back_vector");
        return false;
    }
    return true;
}

static bool accept_client(server_t *server, int client_fd)
{
    struct pollfd tmp = {
        .events = POLLIN | POLLOUT | POLLERR | POLLHUP,
        .fd = client_fd,
        .revents = 0
    };

    server->server = push_back_vector(server->server, &tmp);
    return create_infos(server);
}

bool connect_client(server_t *server)
{
    ssize_t cliend_fd = get_client_fd(server->server->fd);

    if (cliend_fd == -1) {
        return false;
    }
    return accept_client(server, cliend_fd);
}
