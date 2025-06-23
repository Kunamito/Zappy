/*
** EPITECH PROJECT, 2024
** include
** File description:
** commands
*/

#ifndef COMMANDS_H
#define COMMANDS_H
#include "game_infos.h"
#include "server.h"
#include "math_vector.h"

typedef bool (*command_f_t)(server_t *, size_t, char const *);

typedef struct command_s {
    char *symbol;
    command_f_t command;
    size_t cast_time;
} command_t;

typedef struct manager_s {
    client_type_t type;
    command_t *command_tab;
    size_t nb_command;
    command_f_t default_command;
} manager_t;

bool move_forward(server_t *, size_t, char const *);
bool turn_right(server_t *, size_t, char const *);
bool turn_left(server_t *, size_t, char const *);
bool look(server_t *, size_t, char const *);
bool send_inventory(server_t *, size_t, char const *);
bool send_broadcast(server_t *, size_t, char const *);
bool send_connection_nb(server_t *, size_t, char const *);
bool dup_player(server_t *, size_t, char const *);
bool eject_players(server_t *, size_t, char const *);
bool take_object(server_t *, size_t, char const *);
bool set_object(server_t *, size_t, char const *);

bool incantate(server_t *, size_t, char const *);
bool finish_incantation(server_t *server, size_t index, char const *);
bool check_ingredients(tile_infos_t *tile, size_t level);

static const command_t AI_COMMAND_TAB[] = {
    {"Forward", move_forward, 7},
    {"Right", turn_right, 7},
    {"Left", turn_left, 7},
    {"Look", look, 7},
    {"Inventory", send_inventory, 1},
    {"Broadcast", send_broadcast, 7},
    {"Connect_nbr", send_connection_nb, 0},
    {"Fork", dup_player, 42},
    {"Eject", eject_players, 7},
    {"Take", take_object, 7},
    {"Set", set_object, 7},
    {"Incantation", incantate, 0},
};

bool map_size(server_t *, size_t, char const *);
bool tile_content(server_t *, size_t, char const *);
bool all_tile_content(server_t *, size_t, char const *);
bool team_names(server_t *, size_t, char const *);
bool player_position(server_t *, size_t, char const *);
bool player_level(server_t *, size_t, char const *);
bool player_inventory(server_t *, size_t, char const *);

bool time_unit_get(server_t *, size_t, char const *);
bool time_unit_set(server_t *, size_t, char const *);

static const command_t GUI_COMMAND_TAB[] = {
    {"msz", map_size, 0},
    {"bct", tile_content, 0},
    {"mct", all_tile_content, 0},
    {"tna", team_names, 0},
    {"ppo", player_position, 0},
    {"plv", player_level, 0},
    {"pin", player_inventory, 0},
    {"sgt", time_unit_get, 0},
    {"sst", time_unit_set, 0},
};

bool send_ko(server_t *, size_t, char const *);
bool send_ok(server_t *server, size_t index);
bool send_string(command_queue_t **queue, char const *message);
bool send_to_gui(server_t *server, char const *message);
bool check_team(server_t *, size_t, char const *);

static const manager_t MANAGER_TAB[] = {
    {PLAYER, (command_t *) AI_COMMAND_TAB,
        sizeof(AI_COMMAND_TAB) / sizeof(command_t), send_ko},
    {GRAPHICAL, (command_t *) GUI_COMMAND_TAB,
        sizeof(GUI_COMMAND_TAB) / sizeof(command_t), send_ko},
    {UNKNOW, NULL, 0, check_team},
};

static const size_t NB_MANAGER = sizeof(MANAGER_TAB) / sizeof(manager_t);

bool gui_player_egg_layed(server_t *server, size_t i, egg_t *egg);
bool gui_player_egg_death(server_t *server, size_t i, egg_t *egg);
bool gui_player_egg_born(server_t *server, size_t i, egg_t *egg);
bool gui_player_lay_egg(server_t *server, size_t i);

bool gui_player_broadcast(server_t *server, size_t i, char const *args);
bool gui_player_connection(server_t *server, size_t i);
bool gui_player_kicked(server_t *server, size_t i);
bool gui_player_death(server_t *server, size_t i);

bool gui_player_incantation_end(
    server_t *server, size_t i, pos_t *tile, bool result);
bool gui_player_incantation(server_t *server,
    client_infos_t **players, pos_t const *pos);
bool gui_end_of_game(server_t *server, char const *winnerTeam);
bool gui_message(server_t *server, char const *msg);
bool gui_player_collect(server_t *server, size_t i, int ressource);
bool gui_player_drop_ressource(server_t *server, size_t i, int ressource);
bool welcome_bundle(server_t *server, size_t index);
#endif
