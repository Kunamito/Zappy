/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** simulation
*/

#include <stdlib.h>
#include <string.h>
#include "linked_lists.h"
#include "queries/commands.h"
#include "server.h"
#include "vector.h"

static bool compare_commands(char const *command, char const *symbol)
{
    size_t len = strlen(symbol);

    if (strlen(command) < len || strncmp(command, symbol, len) != 0) {
        return false;
    }
    return command[len] == '\0' || command[len] == ' ';
}

static bool execute_command(server_t *server,
    size_t index, char const *command, manager_t const *manager)
{
    for (size_t i = 0; i < manager->nb_command; i++) {
        if (compare_commands(command, manager->command_tab[i].symbol)) {
            return (manager->command_tab[i].command(command +
                strlen(manager->command_tab[i].symbol), server, index));
        }
    }
    return false;
}

static bool execute_manager(server_t *server, size_t index, char const *command)
{
    for (size_t i = 0; i < NB_MANAGER; i++) {
        if (MANAGER_TAB[i].type == server->client_infos[index].type &&
            !execute_command(server, index, command, &MANAGER_TAB[i])) {
            return MANAGER_TAB[i].default_command(command, server, index);
        }
    }
    return false;
}

static bool process_infos(server_t *server, size_t index)
{
    bool r_value = true;

    if (ll_size(server->client_infos[index].to_execute) == 0) {
        return true;
    }
    r_value = execute_manager(server,
        index, server->client_infos[index].to_execute->command);
    free(server->client_infos[index].to_execute->command);
    ll_pop_front(&server->client_infos[index].to_execute);
    return r_value;
}

bool simulate(server_t *server)
{
    for (int i = 0; i < (int)(vector_size(server->server) - 1); i++) {
        if (!process_infos(server, i)) {
            exterminate_client_from_universer_surface_and_beyond(server, i);
            i--;
        }
    }
    return true;
}
