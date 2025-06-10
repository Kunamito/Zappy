#pragma once
#include <functional>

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

    static inline const std::map<std::string,
                                 std::function<void(GameInfo &, Response &)>>
        MAP = {
            {"WELCOME", Handlers::Welcome}, {"msz", Handlers::mapSize},
            {"bct", Handlers::TileContent}, {"tna", Handlers::TeamName},
            {"pnw", Handlers::NewPlayer},   {"ppo", Handlers::PlayerPos},
            {"plv", Handlers::PlayerLevel},
    };
};
