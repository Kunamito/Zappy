#include <unistd.h>

#include <cstdlib>
#include <iostream>
#include <ostream>
#include <string>

#include "Client.hpp"
#include "CustomError.hpp"
#include "graphical/Core.hpp"
#include "utils/Vector.hpp"
void CallServ(ClientArgs args, GameInfo &game, std::atomic<bool> &running) {
    try {
        Client client(args);
        while (running) {
            client.doQueries(game);
            try {
                client.doBroadcasts(game);
            } catch (ServException &ex) {
                Logger::log(Logger::LogLevel::DEBUG, ex.what());
                running = false;
            }
            if (!game.fullyRunning && game.updateLockers()) {
                game.GameLock.unlock();
            }
        }
    } catch (Exception &exc) {
        running = false;
        Logger::log(Logger::LogLevel::ERR, exc.what());
    }
}

static std::optional<ClientArgs> parseArgs(int argc, char **argv) {
    ClientArgs args;
    args.port = -1;
    for (int i = 1; i < argc; i++) {
        std::string arg(argv[i]);
        if (arg == "--help") {
            std::cout << "./zappy_client -h <ip> -p <port> [-d]" << std::endl;
            return std::nullopt;
        }
        if (arg == "-d") {
            logLevel = Logger::LogLevel::DEBUG;
            continue;
        }
        if (arg == "-i") {
            logLevel = Logger::LogLevel::INFOS;
            continue;
        }
        if (arg == "-p") {
            if (argv[i + 1] == nullptr) {
                return std::nullopt;
            }
            try {
                int n = std::stoi(std::string(argv[i + 1]));
                args.port = n;
                i += 1;
                continue;
            } catch (std::exception &e) {
                Logger::log(Logger::LogLevel::ERR,
                            std::format("Invalid port: {}", argv[i + 1]));
                return std::nullopt;
            }
        }
        if (arg == "-h") {
            if (argv[i + 1] == nullptr) {
                return std::nullopt;
            }
            args.address = std::string(argv[i + 1]);
        }
    }
    if (args.address == "") {
        return std::nullopt;
    }
    if (args.port == -1) {
        return std::nullopt;
    }
    return args;
}

void RunGame(GameInfo &game, std::atomic<bool> &running) {
    Core core(800, 600, Math::Vector3D(20), 120, game);

    core.run(running);
    running = false;
}

int main(int argc, char **argv) {
    std::srand(time(nullptr));
    GameInfo game;
    game.GameLock.lock();

    std::optional<ClientArgs> args = parseArgs(argc, argv);
    if (!args.has_value()) {
        std::cerr << "./zappy_client -h <ip> -p <port> [-d]" << std::endl;
        return 84;
    }
    std::atomic<bool> running = true;
    std::thread servThread(CallServ, args.value(), std::ref(game),
                           std::ref(running));

    game.GameLock.lock();
    RunGame(game, running);
    servThread.join();
    return 0;
}
