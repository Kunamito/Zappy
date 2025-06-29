#pragma once

#include <unistd.h>

#include <atomic>
#include <functional>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <utility>

#include "Cclient.hpp"
#include "CircularBuffer.hpp"
#include "Data/Egg.hpp"
#include "Data/Map.hpp"
#include "Data/Player.hpp"
#include "Events.hpp"
#include "MutexEncap.hpp"
#include "SafeQueue.hpp"

struct TeamInfo {
    std::string TeamName;
    std::vector<Player> Players;
    std::vector<Egg> Eggs;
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
    void setTimeUnit(double unit) {
        queries.push({"sst", std::to_string(unit)});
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
    std::vector<std::vector<Tile>> getTilesLoc() {
        return _tiles.getter();
    }
    std::optional<std::map<std::string, bool>> getTeams() {
        return _teams.getterTry();
    }
    std::map<std::string, bool> getTeamsLoc() {
        return _teams.getter();
    }
    CircularBuffer getBroadcastsLoc() {
        return _broadcasts.getter();
    }
    CircularBuffer getServerMessages() {
        return _serverMessages.getter();
    }
    std::optional<std::map<std::string, Player>> getPlayers() {
        return _players.getterTry();
    }
    std::map<std::string, Player> getPlayersLoc() {
        return _players.getter();
    }
    std::map<std::string, Egg> getEggsLoc() {
        return _eggs.getter();
    }
    std::optional<Player> getPlayer(std::string id) {
        return _players.accesscpy<std::optional<Player>>(
            [id](std::map<std::string, Player> &p) {
                if (p.find(id) == p.end()) {
                    return std::optional<Player>(std::nullopt);
                }
                return std::optional<Player>(p.at(id));
            });
    }
    double getSpeed() {
        return _timeUnit;
    }
    TeamInfo getTeamInfos(std::string teamname) {
        TeamInfo t;
        t.TeamName = teamname;

        for (auto const &[key, value] : _players.getter()) {
            if (value.getTeamName() == teamname) {
                t.Players.push_back(value);
            }
        }
        for (auto const &[key, value] : _eggs.getter()) {
            if (value.TeamName == teamname) {
                t.Eggs.push_back(value);
            }
        }
        return t;
    }
    Egg getEgg(std::string teamname) {
        return _eggs.access<Egg>(
            [teamname](std::map<std::string, Egg> const &eggs) {
                return eggs.find(teamname)->second;
            });
    }
    bool playerExists(std::string id) {
        return _players.access<bool>(
            [id](std::map<std::string, Player> const &players) {
                return players.find(id) != players.end();
            });
    }
    bool eggExists(std::string id) {
        return _eggs.access<bool>([id](std::map<std::string, Egg> const &eggs) {
            return eggs.find(id) != eggs.end();
        });
    }
    bool eggExists(size_t y, size_t x) {
        for (const auto &[_, egg] : this->getEggsLoc()) {
            if (egg._Ypos == y && egg._Xpos == x) {
                return true;
            }
        }
        return false;
    }

    std::map<std::string, std::pair<int, std::function<void(GameInfo &info)>>> &
    getLockers() {
        return lockers_;
    }
    void sendLockers() {
        updateMapSize();
        updateTimeUnit();
        updateAllTiles();
        updateTeamNames();
    }

    bool updateLockers() {
        for (auto const &[key, value] : lockers_) {
            if (value.first > 0) {
                return false;
            }
        }
        fullyRunning = true;
        return true;
    }

    std::mutex GameLock;
    bool fullyRunning = false;
    EventsManager _events;

   private:
    std::map<std::string, std::pair<int, std::function<void(GameInfo &info)>>>
        lockers_ = {
            {"WELCOME", {1, [](GameInfo &info) { info.sendLockers(); }}},
            {"msz",
             {1,
              [](GameInfo &info) {
                  info.lockers_.insert(
                      {"bct",
                       {info._mapX * info._mapY, [](GameInfo &info) {}}});
              }}}

    };
    std::atomic<int> _mapX;
    std::atomic<int> _mapY;
    MutexWrapper<std::vector<std::vector<Tile>>> _tiles;
    MutexWrapper<std::map<std::string, bool>> _teams;
    MutexWrapper<std::map<std::string, Player>> _players;
    MutexWrapper<std::map<std::string, Egg>> _eggs;
    MutexWrapper<CircularBuffer> _broadcasts;
    MutexWrapper<CircularBuffer> _serverMessages;
    std::atomic<double> _timeUnit;
    MutexWrapper<std::string> _endGameString;
    std::atomic<bool> _running;
};
