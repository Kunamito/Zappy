#pragma once
#include <functional>
#include <sstream>

#include "GameInfo.hpp"
class Handlers {
   public:
    static void mapSize(GameInfo &info, Response &response);
    static void Welcome(GameInfo &info, Response &response);
    static void TileContent(GameInfo &info, Response &response);
    static void TeamName(GameInfo &info, Response &response);
    static void NewPlayer(GameInfo &info, Response &response);
    static void PlayerPos(GameInfo &info, Response &response);
    static void PlayerLevel(GameInfo &info, Response &response);
    static void PlayerInventory(GameInfo &info, Response &response);
    static void PlayerExpulsion(GameInfo &info, Response &response);
    static void PlayerDie(GameInfo &info, Response &response);

    static void PlayerBroadCast(GameInfo &info, Response &response);
    static void PlayerIncantation(GameInfo &info, Response &response);
    static void PlayerEggLayer(GameInfo &info, Response &response);
    static void RessourceDropped(GameInfo &info, Response &response);
    static void RessourceCollected(GameInfo &info, Response &response);
    static void EggConnection(GameInfo &info, Response &response);
    static void EggDeath(GameInfo &info, Response &response);
    static int getId(std::stringstream &stream);

    static inline const std::map<std::string,
                                 std::function<void(GameInfo &, Response &)>>
        MAP = {
            {"WELCOME", Handlers::Welcome}, {"msz", Handlers::mapSize},
            {"bct", Handlers::TileContent}, {"tna", Handlers::TeamName},
            {"pnw", Handlers::NewPlayer},   {"ppo", Handlers::PlayerPos},
            {"plv", Handlers::PlayerLevel}, {"pin", Handlers::PlayerInventory},
            {"pex", PlayerExpulsion},       {"pdi", PlayerDie}};
};
