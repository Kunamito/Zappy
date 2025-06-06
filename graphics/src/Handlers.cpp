
#include <iostream>

#include "GameInfo.hpp"

namespace Handlers {

void Welcome(GameInfo &info, Response &response) {
    info.queries.push({"GRAPHIC"});
}

void mapSize(GameInfo &info, Response &response) {
    std::cout << response.content << std::endl;
}

}  // namespace Handlers
