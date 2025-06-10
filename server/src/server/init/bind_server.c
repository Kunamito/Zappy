/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** server
*/

#include <stdio.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include "server.h"
#include "vector.h"

static void fill_addr(struct sockaddr_in *addr,
    int port, char const *const address)
{
    addr->sin_family = AF_INET;
    addr->sin_port = htons(port);
    addr->sin_addr.s_addr = inet_addr(address);
}

static bool config_socket(int socket_fd)
{
    int option = 1;

    if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT,
        &option, sizeof(int)) < 0) {
        perror("setsockopt(SO_REUSEADDR) failed");
        return false;
    }
    return true;
}

bool bind_server(server_t *server, const arguments_t *args)
{
    struct sockaddr_in addr = {0};
    struct pollfd tmp = {.fd = -1, .events = POLLIN, .revents = 0};

    server->server = push_back_vector(server->server, &tmp);
    server->server->fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->server->fd == -1) {
        perror("socket");
        return false;
    }
    if (!config_socket(server->server->fd)) {
        return false;
    }
    fill_addr(&addr, args->port, "127.0.0.1");
    if (bind(server->server->fd,
        (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("Error creating socket");
        return false;
    }
    return true;
}
