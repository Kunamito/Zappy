
#include "Handlers.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "CustomError.hpp"
#include "GameInfo.hpp"
#include "Logger.hpp"

void Handlers::Welcome(GameInfo &info, Response &response) {
    info.queries.push({"GRAPHIC"});
}

void Handlers::mapSize(GameInfo &info, Response &response) {
    int X, Y = 0;
    std::stringstream data(response.content);
    data >> X >> Y;

    if (data.fail()) {
        return;
    }
    info._mapX = X;
    info._mapY = Y;
    info._tiles.modifie([Y, X](std::vector<std::vector<Tile>> &tiles) {
        tiles.resize(Y);
        for (auto i : tiles) {
            i.resize(X);
        }
    });
}

void Handlers::TileContent(GameInfo &info, Response &response) {
    int X, Y = 0;
    std::stringstream data(response.content);
    data >> X >> Y;

    if (data.fail()) {
        return;
    }
    try {
        Ressources r(data);
        info._tiles.modifie([r, Y, X](std::vector<std::vector<Tile>> &tiles) {
            tiles[Y][X]._ressources = r;
        });
    } catch (SerializeException &e) {
        Logger::log(Logger::LogLevel::ERR, e.what());
    }
}

void Handlers::TeamName(GameInfo &info, Response &response) {
    if (response.content == "") {
        return;
    }
    info._teams.modifie([response](std::map<std::string, bool> &t) {
        t.insert({response.content, true});
    });
}

int Handlers::getId(std::stringstream &stream) {
    if (stream.get() != '#') {
        return -1;
    }
    int n;
    stream >> n;
    if (stream.fail()) {
        return -1;
    }
    return n;
}

void Handlers::NewPlayer(GameInfo &info, Response &response) {
    if (response.content == "") {
        return;
    }

    std::map<int, Player> &players = info._players.modifie();
    try {
        std::stringstream stream(response.content);
        int n = getId(stream);
        if (n == -1) {
            throw SerializeException("player id");
        }
        Player p(stream);
        info._players.modifie(
            [n, p](std::map<int, Player> &players) { players.insert({n, p}); });
    } catch (SerializeException &e) {
        Logger::log(Logger::LogLevel::ERR, e.what());
    }
}

void Handlers::PlayerPos(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    int n, X, Y;
    n = getId(stream);
    if (n == -1) {
        throw SerializeException("player id");
    }
    std::string orient;
    stream >> X >> Y >> orient;
    if (stream.fail() || X < 0 || Y < 0 ||
        STR_ORIENT.find(orient) == STR_ORIENT.end()) {
        return;
    }

    info._players.modifie([n, X, Y, orient](std::map<int, Player> &players) {
        if (players.find(n) == players.end()) {
            return;
        }
        players[n]._orientation = STR_ORIENT.find(orient)->second;
        players[n]._Xpos = X;
        players[n]._Ypos = Y;
    });
}

void Handlers::PlayerLevel(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    int n, L;
    n = getId(stream);
    if (n == -1) {
        throw SerializeException("player id");
    }
    stream >> L;
    if (stream.fail() || L < 0) {
        return;
    }
    info._players.modifie([n, L](std::map<int, Player> &players) {
        if (players.find(n) == players.end()) {
            return;
        }
        players[n]._level = L;
    });
}

void Handlers::PlayerInventory(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    int n, X, Y;
    n = getId(stream);
    if (n == -1) {
        throw SerializeException("player id");
    }
    stream >> X >> Y;
    if (stream.fail() || X < 0 || Y < 0) {
        return;
    }
    Ressources r;
    try {
        r = Ressources(stream);
    } catch (SerializeException &e) {
    }
    info._players.modifie([n, X, Y, r](std::map<int, Player> &players) {
        if (players.find(n) == players.end()) {
            return;
        }
        players[n]._Xpos = X;
        players[n]._Ypos = Y;
        players[n]._inventory = r;
    });
}

void Handlers::PlayerExpulsion(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    int n;
    n = getId(stream);
    if (n == -1) {
        throw SerializeException("player id");
    }
    info._players.modifie([n](std::map<int, Player> &players) {
        if (players.find(n) == players.end()) {
            return;
        }
        players.erase(n);
    });
}

void Handlers::PlayerDie(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    int n;
    n = getId(stream);
    if (n == -1) {
        throw SerializeException("player id");
    }
    info._players.modifie([n](std::map<int, Player> &players) {
        if (players.find(n) == players.end()) {
            return;
        }
        players.erase(n);
    });
}
