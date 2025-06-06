#pragma once
#include <string>

#include "Cclient.hpp"
#include "SafeQueue.hpp"

class GameInfo {
   public:
    SafeQueue<Query> queries;
    std::string teamName;

    std::atomic<unsigned int> mapX;
    std::atomic<unsigned int> mapY;
};
