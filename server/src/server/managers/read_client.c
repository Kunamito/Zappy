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
#include "getters.h"

static ssize_t read_client_buffer(server_t *server, size_t index)
{
    ssize_t size = read(
        server->clients[index].fd,
        client_infos(server, index)->buffer_handler.buffer +
        client_infos(server, index)->buffer_handler.write,
        BUFFER_SIZE - client_infos(server, index)->buffer_handler.write
    );

    if (size == -1) {
        return -1;
    }
    client_infos(server, index)->buffer_handler.write += size;
    if (client_infos(server, index)->buffer_handler.write >= BUFFER_SIZE) {
        client_infos(server, index)->buffer_handler.write -= BUFFER_SIZE;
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

static int dup_command(char **str, buffer_t *buffer)
{
    ssize_t lenght = get_command_lenght(buffer);

    if (lenght == -1) {
        return 0;
    }
    *str = calloc((lenght + 2), sizeof(char));
    if (!*str) {
        perror("calloc");
        return -1;
    }
    for (size_t i = 0; i < (size_t)lenght; i++) {
        (*str)[i] = *(buffer->buffer + ((buffer->read + i) % BUFFER_SIZE));
    }
    (*str)[lenght] = '\0';
    buffer->buffer[(buffer->read + lenght) % BUFFER_SIZE] = '\0';
    buffer->read = (buffer->read + lenght + 1) % BUFFER_SIZE;
    return 1;
}

static bool extract_command(server_t *server, size_t index)
{
    char *command = NULL;
    command_queue_t *node = NULL;

    if (dup_command(&command,
        &client_infos(server, index)->buffer_handler) == -1)
        return false;
    if (!command)
        return true;
    if (ll_size(client_infos(server, index)->to_execute) >= 10) {
        free(command);
        return true;
    }
    node = calloc(1, sizeof(command_queue_t));
    if (!node)
        return -1;
    node->command = command;
    ll_push_back(&client_infos(server, index)->to_execute, node);
    return extract_command(server, index);
}

bool read_client_socket(server_t *server, size_t index)
{
    ssize_t size = read_client_buffer(server, index);

    printf("read\n");
    if (size == -1) {
        perror("read");
        return false;
    }
    if (size == 0) {
        return false;
    }
    printf("extract\n");
    return extract_command(server, index);
}
