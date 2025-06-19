/*
** EPITECH PROJECT, 2024
** zappy server
** File description:
** simulation
*/

#include <stdlib.h>
#include <string.h>
#include "clock.h"
#include "getters.h"
#include "inventory.h"
#include "queries/commands.h"
#include "server.h"
#include "vector.h"
#include "linked_lists.h"
#include "queries/awaiting_commands.h"

static bool compare_commands(char const *command, char const *symbol)
{
    size_t len = strlen(symbol);

    if (strlen(command) < len || strncmp(command, symbol, len) != 0) {
        return false;
    }
    return command[len] == '\0' || command[len] == ' ';
}

static bool execute_command(server_t *server, size_t index,
    char const *command, manager_t const *manager)
{
    for (size_t i = 0; i < manager->nb_command; i++) {
        if (compare_commands(command, manager->command_tab[i].symbol)) {
            client_infos(server, index)->awaiting_command =
                (awaiting_command_t) {
                    .command = (bool (*)(void *, size_t, char const *)) manager
                        ->command_tab[i]
                        .command,
                    .timer = server->now
                        + ((manager->command_tab[i].cast_time * 1000)
                            / server->frequency),
                    .args = command + strlen(manager->command_tab[i].symbol)};
            return true;
        }
    }
    return false;
}

static bool execute_manager(
    server_t *server, size_t index, char const *command)
{
    bool r_value = true;

    for (size_t i = 0; i < NB_MANAGER; i++) {
        if (MANAGER_TAB[i].type != client_infos(server, index)->type) {
            continue;
        }
        if (!execute_command(server, index, command, &MANAGER_TAB[i])) {
            r_value = MANAGER_TAB[i].default_command(server, index, command);
            free(client_infos(server, index)->to_execute->command);
            ll_pop_front(&client_infos(server, index)->to_execute);
            return r_value;
        } else {
            return true;
        }
    }
    return false;
}

static bool update_guis(server_t *server, size_t i)
{
    char buffer[256] = {0};

    snprintf(buffer, 255, "pdi #%s\n", server->client_infos[i].id);
    return send_to_gui(server, buffer);
}

static bool check_food(server_t *server, size_t index)
{
    if (client_infos(server, index)->type != PLAYER
        || (game_infos(server, index)->die_time > server->now)) {
        return true;
    }
    if (game_infos(server, index)->inventory[FOOD] > 0) {
        game_infos(server, index)->inventory[FOOD] -= 1;
        game_infos(server, index)->die_time +=
            (126 * 1000) / server->frequency;
        return true;
    } else if (!game_infos(server, index)->dead) {
        send_string(&client_infos(server, index)->to_send, "dead\n");
        game_infos(server, index)->dead = true;
        return false;
    }
    return false;
}

static bool check_timer(server_t *server, size_t index)
{
    bool (*command)(void *, size_t, const char *) = NULL;

    if (client_infos(server, index)->awaiting_command.timer > server->now) {
        return true;
    }
    if (!client_infos(server, index)->awaiting_command.command) {
        return false;
    }
    command = client_infos(server, index)->awaiting_command.command;
    command(server, index,
        client_infos(server, index)->awaiting_command.args);
    if (command == client_infos(server, index)->awaiting_command.command) {
        client_infos(server, index)->awaiting_command.command = NULL;
        free(client_infos(server, index)->to_execute->command);
        ll_pop_front(&client_infos(server, index)->to_execute);
    }
    return true;
}

static bool process_infos(server_t *server, size_t index)
{
    if (!check_food(server, index)) {
        update_guis(server, index);
        return true;
    }
    if (!check_timer(server, index)
        && ll_size(client_infos(server, index)->to_execute) > 0) {
        return execute_manager(
            server, index, client_infos(server, index)->to_execute->command);
    }
    return true;
}

bool simulate(server_t *server)
{
    ssize_t now = get_now();

    if (now == -1) {
        return false;
    }
    server->now = now;
    if (server->now > server->map.timer) {
        place_ressources(&server->map);
        server->map.timer = (server->now + (1000 * 20)) / server->frequency;
    }
    for (int i = 0; i < (int) vector_size(server->client_infos); i++) {
        if ((server->client_infos[i].type == PLAYER
                && server->client_infos[i].game_info->dead
                && ll_size(server->client_infos[i].to_send) == 0)
            || !process_infos(server, i)) {
            exterminate_client_from_universer_surface_and_beyond(server, i);
            i--;
        }
    }
    return true;
}
