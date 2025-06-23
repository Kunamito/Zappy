#pragma once

#include <array>
#include <atomic>
#include <map>
#include <optional>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

#include "Cclient.hpp"
#include "CircularBuffer.hpp"
#include "CustomError.hpp"
#include "Events.hpp"
#include "MutexEncap.hpp"
#include "SafeQueue.hpp"

class Ressources {
   public:
    Ressources() {
    }

    Ressources(std::stringstream &stream) {
        for (int i = 0; i < _ressources.size(); i++) {
            stream >> _ressources[i];
            if (stream.fail()) {
                throw SerializeException("ressources: " + stream.str());
            }
        }
    }

    enum RessourcesIdx {
        food = 0,
        linemate = 1,
        deraumere = 2,
        sibur = 3,
        mendiane = 4,
        phiras = 5,
        thystame = 6,
    };

    int getRessourceAmmount(RessourcesIdx ressource) {
        return _ressources[ressource];
    }

    void setRessourceAmmount(RessourcesIdx ressource, int incc) {
        _ressources[ressource] += incc;
    }

    friend std::ostream &operator<<(std::ostream &stream,
                                    const Ressources &res) {
        stream << "food: " << res._ressources[food] << std::endl;
        stream << "linemate: " << res._ressources[linemate] << std::endl;
        stream << "deraumere: " << res._ressources[deraumere] << std::endl;
        stream << "sibur: " << res._ressources[sibur] << std::endl;
        stream << "mendiane: " << res._ressources[mendiane] << std::endl;
        stream << "phiras: " << res._ressources[phiras] << std::endl;
        stream << "thystame: " << res._ressources[thystame] << std::endl;
        return stream;
    }

   private:
    std::array<int, 7> _ressources = {0, 0, 0, 0, 0, 0, 0};
};

enum Orientation {
    North,
    South,
    East,
    West,
};

static const std::map<std::string, Orientation> STR_ORIENT = {
    {"N", North},
    {"S", South},
    {"E", East},
    {"W", West},
};
static const std::map<Orientation, std::string> ORIENT_STR = {
    {North, "N"},
    {South, "S"},
    {East, "E"},
    {West, "W"},
};

struct Egg {
    std::string playerid;
    std::string TeamName;
    int _Ypos;
    int _Xpos;

    friend std::ostream &operator<<(std::ostream &stream, const Egg &res) {
        stream << "playerid: " << res.playerid << std::endl;
        stream << "TeamName: " << res.TeamName << std::endl;
        stream << "X: " << res._Xpos << std::endl;
        stream << "Y: " << res._Ypos << std::endl;
        return stream;
    }
};

class Tile {
   public:
    Ressources getRessources() {
        return _ressources;
    }
    // Setters
    friend class Handlers;
    friend std::ostream &operator<<(std::ostream &stream, const Tile &res) {
        stream << "ressources: " << std::endl << res._ressources;
        stream << "X: " << res._Xpos << std::endl;
        stream << "Y: " << res._Ypos << std::endl;
        return stream;
    }

   private:
    Ressources _ressources;
    int _Ypos;
    int _Xpos;
};

class Player {
   public:
    Player() {
    }
    Player(std::stringstream &stream, std::string id) {
        stream >> _Xpos >> _Ypos;

        if (stream.fail() || _Xpos < 0 || _Ypos < 0) {
            throw SerializeException("player pos");
        }
        _id = id;
        std::string orien;
        stream >> orien;
        if (STR_ORIENT.find(orien) == STR_ORIENT.end()) {
            throw SerializeException("player orientation");
        }
        _orientation = STR_ORIENT.find(orien)->second;
        stream >> _level >> _teamName;
        if (stream.fail()) {
            throw SerializeException("player pos");
        }
    }
    bool isEncanting() {
        return _incanting;
    }

    // Setters
    friend class Handlers;

    // getters
    int getPosX() const {
        return this->_Xpos;
    }
    int getPosY() const {
        return this->_Ypos;
    }
    Orientation getOrientation() const {
        return this->_orientation;
    }

    void setPos(int X, int Y) {
        this->_Xpos = X;
        this->_Ypos = Y;
    }

    friend std::ostream &operator<<(std::ostream &stream, const Player &res) {
        stream << "inventory: " << std::endl << res._inventory;
        stream << "X: " << res._Xpos << std::endl;
        stream << "Y: " << res._Ypos << std::endl;
        return stream;
    }

   private:
    std::string _id;
    Orientation _orientation;
    int _level;
    std::string _teamName;
    int _Ypos;
    int _Xpos;
    Ressources _inventory;
    bool _incanting = false;
    bool _incanter = false;
    bool _islaying = false;
};

class GameInfo {
   public:
    SafeQueue<Query> queries;
    // Updaters
    void updateMapSize() {
        queries.push({"msz"});
    }
    void updateTileContent(int X, int Y) {
        queries.push({"bct", std::to_string(X) + " " + std::to_string(Y)});
    }
    void updateAllTiles() {
        queries.push({"mct"});
    }
    void updateTeamNames() {
        queries.push({"tna"});
    }
    void updatePlayerPos(std::string playerNumber) {
        queries.push({"ppo", playerNumber});
    }
    void updatePlayerLevel(std::string playerNumber) {
        queries.push({"plv", playerNumber});
    }
    void updatePlayerInventory(std::string playerNumber) {
        queries.push({"pin", playerNumber});
    }
    void updateTimeUnit() {
        queries.push({"sgt"});
    }
    void setTimeUnit(std::string unit) {
        queries.push({"sgt", unit});
    }

    // Setters
    friend class Handlers;

    // Getters
    int getMapX() {
        return _mapX;
    }
    int getMapY() {
        return _mapY;
    }
    std::optional<std::vector<std::vector<Tile>>> getTiles() {
        return _tiles.getterTry();
    }
    std::optional<std::map<std::string, bool>> getTeams() {
        return _teams.getterTry();
    }
    std::optional<std::map<std::string, Player>> getPlayers() {
        return _players.getterTry();
    }
    std::optional<Player> getPlayer(std::string id) {
        return _players.accesscpy<Player>(
            [id](std::map<std::string, Player> &p) {
                return p.find(id)->second;
            });
    }
    std::optional<EventsManager> getEvents() {
        return _events.getterTry();
    }

   private:
    std::atomic<int> _mapX;
    std::atomic<int> _mapY;
    MutexWrapper<std::vector<std::vector<Tile>>> _tiles;
    MutexWrapper<std::map<std::string, bool>> _teams;
    MutexWrapper<std::map<std::string, Player>> _players;
    MutexWrapper<std::map<std::string, Egg>> _eggs;
    MutexWrapper<EventsManager> _events;
    MutexWrapper<CircularBuffer> _broadcasts;
    MutexWrapper<CircularBuffer> _serverMessages;
    std::atomic<double> _timeUnit;
    MutexWrapper<std::string> _endGameString;
    std::atomic<bool> _running;
};
