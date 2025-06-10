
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
    std::vector<std::vector<Tile>> &tiles = info._tiles.modifie();
    tiles.resize(Y);
    for (auto i : tiles) {
        i.resize(X);
    }
    info._tiles.finishModification();
}

void Handlers::TileContent(GameInfo &info, Response &response) {
    int X, Y = 0;
    std::stringstream data(response.content);
    data >> X >> Y;

    if (data.fail()) {
        return;
    }
    try {
        std::stringstream remainder;
        remainder << data.rdbuf();
        Ressources r(remainder.str());
        std::vector<std::vector<Tile>> &tiles = info._tiles.modifie();
        tiles[Y][X]._ressources = r;
        info._tiles.finishModification();
    } catch (SerializeException &e) {
        Logger::log(Logger::LogLevel::ERR, e.what());
    }
}

void Handlers::TeamName(GameInfo &info, Response &response) {
    if (response.content == "") {
        return;
    }
    std::map<std::string, bool> &teams = info._teams.modifie();
    teams.insert({response.content, true});
    info._teams.finishModification();
}

void Handlers::NewPlayer(GameInfo &info, Response &response) {
    if (response.content == "") {
        return;
    }
    std::map<int, Player> &players = info._players.modifie();
    try {
        std::stringstream stream(response.content);
        stream.get();
        int n;
        stream >> n;
        std::stringstream remainder;
        remainder << stream.rdbuf();
        Player p(remainder.str());
        players.insert({n, p});
    } catch (SerializeException &e) {
        Logger::log(Logger::LogLevel::ERR, e.what());
    }
    info._players.finishModification();
}

void Handlers::PlayerPos(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    int n, X, Y;
    stream.get();
    stream >> n;
    std::stringstream remainder;
    remainder << stream.rdbuf();
    std::string orient;
    stream >> n >> X >> Y >> orient;
    if (stream.fail() || X < 0 || Y < 0 ||
        STR_ORIENT.find(orient) == STR_ORIENT.end()) {
        return;
    }
    std::map<int, Player> &players = info._players.modifie();
    if (players.find(n) == players.end()) {
        info._players.finishModification();
        return;
    }
    players[n]._orientation = STR_ORIENT.find(orient)->second;
    players[n]._Xpos = X;
    players[n]._Ypos = Y;
    info._players.finishModification();
}

void Handlers::PlayerLevel(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    int n, L;
    stream.get();
    stream >> n;
    std::stringstream remainder;
    remainder << stream.rdbuf();
    std::string orient;
    stream >> n >> L >> orient;
    if (stream.fail() || L < 0 || STR_ORIENT.find(orient) == STR_ORIENT.end()) {
        return;
    }
    std::map<int, Player> &players = info._players.modifie();
    if (players.find(n) == players.end()) {
        info._players.finishModification();
        return;
    }
    players[n]._orientation = STR_ORIENT.find(orient)->second;
    players[n]._level = L;
    info._players.finishModification();
}
