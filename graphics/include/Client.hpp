#pragma once

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include <memory>

#include "Cclient.hpp"
#include "GameInfo.hpp"

class Client {
   public:
    Client(ClientArgs args);
    void doQueries(GameInfo &state);
    void doBroadcasts(GameInfo &state);

   private:
    ClientArgs args;
    std::unique_ptr<Cclient> _client_;
};
