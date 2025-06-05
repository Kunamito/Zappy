/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** read into the buffer
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "linked_lists.h"
#include "server.h"

static ssize_t read_client_buffer(server_t *server, size_t index)
{
    ssize_t size = read(
        server->clients[index].fd,
        server->client_infos[index].buffer_handler.buffer +
        server->client_infos[index].buffer_handler.write,
        BUFFER_SIZE - server->client_infos[index].buffer_handler.write
    );

    if (size == -1) {
        return -1;
    }
    server->client_infos[index].buffer_handler.write += size;
    if (server->client_infos[index].buffer_handler.write >= BUFFER_SIZE) {
        server->client_infos[index].buffer_handler.write -= BUFFER_SIZE;
    }
    return size;
}

static ssize_t get_command_lenght(buffer_t *buffer)
{
    for (size_t i = 0;
        *(buffer->buffer + ((buffer->read + i) % BUFFER_SIZE)); i++) {
        if (*(buffer->buffer + ((buffer->read + i) % BUFFER_SIZE)) == '\n') {
            return i;
        }
    }
    return -1;
}

static char *dup_command(buffer_t *buffer)
{
    ssize_t lenght = get_command_lenght(buffer);
    char *str = NULL;

    if (lenght == -1) {
        return NULL;
    }
    str = calloc((lenght + 1), sizeof(char));
    if (!str) {
        perror("calloc");
        return READ_ERROR;
    }
    for (size_t i = 0; i < (size_t)lenght; i++) {
        str[i] = *(buffer->buffer + ((buffer->read + i) % BUFFER_SIZE));
    }
    buffer->buffer[(buffer->read + lenght) % BUFFER_SIZE] = '\0';
    buffer->read = (buffer->read + lenght + 1) % BUFFER_SIZE;
    return str;
}

static bool extract_command(server_t *server, size_t index)
{
    char *command = dup_command(&server->client_infos[index].buffer_handler);
    command_queue_t *node = NULL;

    if (command == READ_ERROR)
        return false;
    if (!command)
        return true;
    if (ll_size(server->client_infos[index].to_execute) >= 10) {
        free(command);
        return true;
    }
    node = calloc(1, sizeof(command_queue_t));
    if (!node)
        return READ_ERROR;
    node->command = command;
    ll_push_back(&server->client_infos[index].to_execute, node);
    return extract_command(server, index);
}

bool read_client_socket(server_t *server, size_t index)
{
    ssize_t size = read_client_buffer(server, index);

    if (size == -1) {
        perror("read");
        return false;
    }
    if (size == 0) {
        return false;
    }
    return extract_command(server, index);
}
