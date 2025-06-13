/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** write clients
*/

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "linked_lists.h"
#include "server.h"
#include "getters.h"

static ssize_t write_node(int fd, command_queue_t *node)
{
    size_t lenght = strlen(node->command);
    ssize_t size = write(fd, node->command, lenght);
    size_t remainging_size = lenght - size;

    if (size == -1) {
        perror("write");
        return -1;
    }
    printf("send: %s\n", node->command);
    memmove(node->command, node->command + size, remainging_size + 1);
    return strlen(node->command);
}

static bool write_client_socket(server_t *server, size_t index)
{
    ssize_t remaining_size = write_node(
        server->clients[index].fd, client_infos(server, index)->to_send);

    if (remaining_size == -1) {
        return false;
    }
    if (remaining_size > 0) {
        return true;
    }
    free(client_infos(server, index)->to_send->command);
    ll_pop_front(&client_infos(server, index)->to_send);
    return true;
}

bool write_client(server_t *server, size_t index)
{
    if (ll_size(client_infos(server, index)->to_send) <= 0) {
        return true;
    }
    return write_client_socket(server, index);
}
