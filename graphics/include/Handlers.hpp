#pragma once
#include <functional>
#include <sstream>
#include <string>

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
    static void PlayerIncantationEnd(GameInfo &info, Response &response);
    static void PlayerEggLayer(GameInfo &info, Response &response);
    static void PlayerEggLayed(GameInfo &info, Response &response);
    static void RessourceDropped(GameInfo &info, Response &response);
    static void RessourceCollected(GameInfo &info, Response &response);
    static void EggConnection(GameInfo &info, Response &response);
    static void EggDeath(GameInfo &info, Response &response);

    static void TimeUnitSetter(GameInfo &info, Response &response);
    static void ServerMessage(GameInfo &info, Response &response);
    static void EndGame(GameInfo &info, Response &response);
    static void UnknowCommand(GameInfo &info, Response &response);
    static void CommandParameter(GameInfo &info, Response &response);

    static std::string getId(std::stringstream &stream);
    static inline const std::map<std::string,
                                 std::function<void(GameInfo &, Response &)>>
        MAP = {
            {"WELCOME", Handlers::Welcome},
            {"msz", Handlers::mapSize},
            {"bct", Handlers::TileContent},
            {"tna", Handlers::TeamName},
            {"pnw", Handlers::NewPlayer},
            {"ppo", Handlers::PlayerPos},
            {"plv", Handlers::PlayerLevel},
            {"pin", Handlers::PlayerInventory},
            {"pex", Handlers::PlayerExpulsion},
            {"pdi", Handlers::PlayerDie},
            {"pbc", Handlers::PlayerBroadCast},
            {"pic", Handlers::PlayerIncantation},
            {"pie", Handlers::PlayerIncantationEnd},
            {"pfk", Handlers::PlayerEggLayer},
            {"pdr", Handlers::RessourceDropped},
            {"pgt", Handlers::RessourceCollected},
            {"enw", Handlers::PlayerEggLayed},
            {"ebo", Handlers::EggConnection},
            {"edi", Handlers::EggDeath},
            {"sgt", Handlers::TimeUnitSetter},
            {"sst", Handlers::TimeUnitSetter},
            {"seg", Handlers::EndGame},
            {"smg", Handlers::ServerMessage},
            {"suc", Handlers::UnknowCommand},
            {"sbp", Handlers::CommandParameter},
    };
};
