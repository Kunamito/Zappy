#pragma once
#include <functional>

#include "GameInfo.hpp"
namespace Handlers {

void mapSize(GameInfo &info, Response &response);
void Welcome(GameInfo &info, Response &response);

static const std::map<std::string, std::function<void(GameInfo &, Response &)>>
    MAP = {
        {"WELCOME", Welcome},
        {"msz", mapSize},

};

}  // namespace Handlers
