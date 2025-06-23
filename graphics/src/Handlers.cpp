#include "Handlers.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "CircularBuffer.hpp"
#include "CustomError.hpp"
#include "Events.hpp"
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
    info._tiles.modify([Y, X](std::vector<std::vector<Tile>> &tiles) {
        tiles.resize(Y);
        for (int i = 0; i < Y; i++) {
            tiles[i].resize(X);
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
        info._tiles.modify([r, Y, X](std::vector<std::vector<Tile>> &tiles) {
            std::cout << X << "x y" << Y << std::endl;
            std::cout << tiles.size() << "X" << std::endl;
            std::cout << tiles[0].size() << "Y" << std::endl;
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
    info._teams.modify([response](std::map<std::string, bool> &t) {
        t.insert({response.content, true});
    });
}

void Handlers::NewPlayer(GameInfo &info, Response &response) {
    if (response.content == "") {
        return;
    }

    try {
        std::stringstream stream(response.content);
        std::string n;
        stream >> n;
        if (stream.fail()) {
            throw SerializeException("id");
        }
        Player p(stream, n);
        info._players.modify([n, p](std::map<std::string, Player> &players) {
            players.insert({n, p});
        });

        info._events.modify([n](EventsManager &evts) {
            evts.pushEvent(Events::playerBorn(n));
        });
        Logger::log(Logger::LogLevel::DEBUG, "New player: " + n);
    } catch (SerializeException &e) {
        Logger::log(Logger::LogLevel::ERR, e.what());
    }
}

void Handlers::PlayerPos(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    int X, Y;
    std::string n;
    stream >> n;
    if (stream.fail()) {
        throw SerializeException("id");
    }
    std::string orient;
    stream >> X >> Y >> orient;
    if (stream.fail() || X < 0 || Y < 0 ||
        STR_ORIENT.find(orient) == STR_ORIENT.end()) {
        return;
    }

    info._players.modify(
        [n, X, Y, orient](std::map<std::string, Player> &players) {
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
    int L;
    std::string n;
    stream >> n;
    if (stream.fail()) {
        throw SerializeException("id");
    }
    stream >> L;
    if (stream.fail() || L < 0) {
        return;
    }
    info._players.modify([n, L](std::map<std::string, Player> &players) {
        if (players.find(n) == players.end()) {
            return;
        }
        players[n]._level = L;
    });
}

void Handlers::PlayerInventory(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    int X, Y;
    std::string n;
    stream >> n;
    if (stream.fail()) {
        throw SerializeException("id");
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
    info._players.modify([n, X, Y, r](std::map<std::string, Player> &players) {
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
    std::string n;
    stream >> n;
    if (stream.fail()) {
        throw SerializeException("id");
    }
    info._players.modify([n](std::map<std::string, Player> &players) {
        if (players.find(n) == players.end()) {
            return;
        }
        players.erase(n);
    });
    info._events.modify(
        [n](EventsManager &evts) { evts.pushEvent(Events::playerDeath(n)); });
}

void Handlers::PlayerDie(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    std::string n;
    stream >> n;
    if (stream.fail()) {
        throw SerializeException("id");
    }
    info._players.modify([n](std::map<std::string, Player> &players) {
        if (players.find(n) == players.end()) {
            return;
        }
        players.erase(n);
    });
    info._events.modify(
        [n](EventsManager &evts) { evts.pushEvent(Events::playerDeath(n)); });
}

void Handlers::PlayerBroadCast(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    std::string n;
    stream >> n;
    if (stream.fail()) {
        throw SerializeException("id");
    }
    info._broadcasts.modify([n, &stream](CircularBuffer &bd) {
        std::string s;
        stream >> s;
        bd.push(s);
    });
}

void Handlers::PlayerIncantation(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    std::vector<std::string> playersid;
    int X, Y;

    stream >> X >> Y;
    if (stream.fail() || X < 0 || Y < 0) {
        return;
    }
    std::string s;
    while (std::getline(stream, s, ' ')) {
        std::stringstream l;
        l = std::stringstream(s);
        std::string n;
        stream >> n;
        if (stream.fail()) {
            break;
        }
        playersid.push_back(n);
    }
    info._players.modify(
        [X, Y, playersid, &info](std::map<std::string, Player> &players) {
            players.find(playersid[0])->second._incanter = true;
            for (auto i : playersid) {
                players.find(i)->second._incanting = true;
                info._events.modify([i, X, Y](EventsManager &evts) {
                    evts.pushEvent(Events::playerEncant(i, X, Y));
                });
            }
        });
}

void Handlers::PlayerIncantationEnd(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    int X, Y;

    stream >> X >> Y;
    if (stream.fail() || X < 0 || Y < 0) {
        return;
    }
    std::string s;
    stream >> s;
    bool success = s == "ok" ? true : false;

    info._players.modify([X, Y, success,
                          &info](std::map<std::string, Player> &players) {
        for (auto i : players) {
            if (i.second._Xpos == X && i.second._Ypos == Y &&
                i.second._incanting) {
                i.second._incanting = false;
                i.second._incanter = false;
            }
            info._events.modify([i, X, Y, success](EventsManager &evts) {
                evts.pushEvent(Events::playerEncantEnd(i.first, X, Y, success));
            });
        }
    });
}

void Handlers::PlayerEggLayer(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    std::string n;
    stream >> n;
    if (stream.fail()) {
        throw SerializeException("id");
    }
    info._players.modify([n](std::map<std::string, Player> &p) {
        p.find(n)->second._islaying = true;
    });
}

void Handlers::RessourceDropped(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    int i;
    std::string n;
    stream >> n;
    if (stream.fail()) {
        throw SerializeException("id");
    }
    stream >> i;
    Player p = info._players.accesscpy<Player>(
        [n, i](std::map<std::string, Player> &p) {
            p.find(n)->second._inventory.setRessourceAmmount(
                (Ressources::RessourcesIdx)i, -1);
            return p.find(n)->second;
        });

    info._tiles.modify([n, p, i](std::vector<std::vector<Tile>> &bd) {
        bd[p._Ypos][p._Xpos]._ressources.setRessourceAmmount(
            (Ressources::RessourcesIdx)i, 1);
    });
}

void Handlers::RessourceCollected(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    int i;
    std::string n;
    stream >> n;
    if (stream.fail()) {
        throw SerializeException("id");
    }
    stream >> i;
    Player p = info._players.accesscpy<Player>(
        [n, i](std::map<std::string, Player> &p) {
            p.find(n)->second._inventory.setRessourceAmmount(
                (Ressources::RessourcesIdx)i, 1);
            return p.find(n)->second;
        });

    info._tiles.modify([n, p, i](std::vector<std::vector<Tile>> &bd) {
        bd[p._Ypos][p._Xpos]._ressources.setRessourceAmmount(
            (Ressources::RessourcesIdx)i, -1);
    });
}

void Handlers::PlayerEggLayed(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    int X, Y;
    std::string n, e;
    stream >> e >> n;
    if (stream.fail()) {
        throw SerializeException("ids");
    }
    stream >> X >> Y;
    if (stream.fail() || X < 0 || Y < 0) {
        return;
    }

    if (info._players.access<bool>([n](std::map<std::string, Player> const &p) {
            return p.find(n) != p.end();
        })) {
        Player p = info._players.accesscpy<Player>(
            [n](std::map<std::string, Player> &p) {
                return p.find(n)->second;
            });

        info._eggs.modify([e, n, X, Y, p](std::map<std::string, Egg> &eggs) {
            eggs.insert({e, {n, p._teamName, X, Y}});
        });
    } else {
        n.erase(0, 1);
        info._eggs.modify([e, n, X, Y](std::map<std::string, Egg> &eggs) {
            eggs.insert({e, {n, n, X, Y}});
        });
    }
}

void Handlers::EggConnection(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    std::string e;
    stream >> e;
    if (stream.fail()) {
        throw SerializeException("egg id");
    }
    Egg p = info._eggs.accesscpy<Egg>(
        [e](std::map<std::string, Egg> &eggs) { return eggs.find(e)->second; });

    info._eggs.modify(
        [e, p](std::map<std::string, Egg> &eggs) { eggs.erase(e); });
}

void Handlers::EggDeath(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    std::string e;
    stream >> e;
    if (stream.fail()) {
        throw SerializeException("egg id");
    }
    Egg p = info._eggs.accesscpy<Egg>(
        [e](std::map<std::string, Egg> &eggs) { return eggs.find(e)->second; });

    info._eggs.modify(
        [e, p](std::map<std::string, Egg> &eggs) { eggs.erase(e); });
}

void Handlers::TimeUnitSetter(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    double ss;
    stream >> ss;
    info._timeUnit = ss;
}

void Handlers::ServerMessage(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    std::string ss;
    stream >> ss;
    info._serverMessages.modify([ss](CircularBuffer &s) { s.push(ss); });
}

void Handlers::EndGame(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    std::string ss;
    stream >> ss;
    info._endGameString.modify([ss](std::string &s) { s = ss; });
    info._running = false;
}

void Handlers::UnknowCommand(GameInfo &info, Response &response) {
}

void Handlers::CommandParameter(GameInfo &info, Response &response) {
}
