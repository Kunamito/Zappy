/*
** EPITECH PROJECT, 2024
** include
** File description:
** commands
*/

#ifndef COMMANDS_H
    #define COMMANDS_H

    #include "server.h"

typedef struct command_s {
    char *symbol;
    bool (*command)(char const *args, server_t *, size_t);
}command_t;

typedef struct manager_s {
    client_type_t type;
    command_t *command_tab;
    size_t nb_command;
    bool (*default_command)(char const *args, server_t *, size_t);
}manager_t;

static const command_t AI_COMMAND_TAB[] = {
    {"Forward", NULL},
    {"Right", NULL},
    {"Left", NULL},
    {"Look", NULL},
    {"Inventory", NULL},
    {"Broadcast", NULL},
    {"Connect_nbr", NULL},
    {"Fork", NULL},
    {"Eject", NULL},
    {"Take", NULL},
    {"Set", NULL},
    {"Incantation", NULL},
};

static const command_t GUI_COMMAND_TAB[] = {
    {"msz", NULL},
    {"bct", NULL},
    {"mct", NULL},
    {"tna", NULL},
    {"ppo", NULL},
    {"plv", NULL},
    {"pin", NULL},
    {"sgt", NULL},
    {"sst", NULL},
};

bool send_ko(char const *, server_t *, size_t);
bool check_team(char const *, server_t *, size_t);

static const manager_t MANAGER_TAB[] = {
    {PLAYER, (command_t *)AI_COMMAND_TAB,
        sizeof(AI_COMMAND_TAB) / sizeof(command_t), send_ko},
    {GRAPHICAL, (command_t *)GUI_COMMAND_TAB,
        sizeof(GUI_COMMAND_TAB) / sizeof(command_t), send_ko},
    {UNKNOW, NULL, 0, check_team},
};

static const size_t NB_MANAGER = sizeof(MANAGER_TAB) / sizeof(manager_t);


#endif
