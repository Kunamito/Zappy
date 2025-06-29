#pragma once
#include <netinet/in.h>
#include <sys/poll.h>

#include <optional>
#include <string>
#include <vector>

#include "ByteArray.hpp"
struct Response {
    std::string code;
    std::string content;
};

struct Query {
    ByteArray code;
    ByteArray query;
};

struct ClientArgs {
    bool debug;
    std::string address;
    int port;
};

static const int ENABLE = 1;
class Cclient {
   public:
    Cclient(std::string address = "0.0.0.0", int port = 0);
    ~Cclient();
    void queryServ(Query &query);
    void catchBroadcasts();
    std::optional<std::vector<Response>> processBroacasts();

   private:
    std::string _readBuffer_;
    int _sock_fd_;
    struct sockaddr_in _socket_;
    struct pollfd _servpoll_;
    static const int _pollTimeout = 5;
};
