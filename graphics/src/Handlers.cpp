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
    info._tiles.modify([X, Y](std::vector<std::vector<Tile>> &tiles) {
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

        std::cout << p.getLevel() << std::endl;
        info._events.pushEvent(Events::playerBorn(p));
        info._events.pushEvent(Events::playerRotate(p, p._orientation));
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
    Orientation newOrientation = STR_ORIENT.find(orient)->second;

    info._players.modify([&info, n, X, Y, newOrientation](
                             std::map<std::string, Player> &players) {
        if (players.find(n) == players.end()) {
            return;
        }
        if (players[n]._orientation != newOrientation) {
            info._events.pushEvent(
                Events::playerRotate(players[n], newOrientation));
        }
        if (players[n]._Xpos != X) {
            info._events.pushEvent(Events::playerMove(players[n], X, 0));
        }
        if (players[n]._Xpos != Y) {
            info._events.pushEvent(Events::playerMove(players[n], Y, 0));
        }

        players[n]._orientation = newOrientation;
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
    info._players.modify([&info, n, L](std::map<std::string, Player> &players) {
        if (players.find(n) == players.end()) {
            return;
        }
    std::cout << players[n]._level << "   " << L << std::endl;
        if (players[n]._level != L) {
            info._events.pushEvent(Events::playerLevelUp(players[n]));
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
    info._players.modify([&info, n](std::map<std::string, Player> &players) {
        if (players.find(n) == players.end()) {
            return;
        }
        players.erase(n);
        info._events.pushEvent(Events::playerDeath(n));
    });
}

void Handlers::PlayerDie(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    std::string n;
    stream >> n;
    if (stream.fail()) {
        throw SerializeException("id");
    }
    info._players.modify([&info, n](std::map<std::string, Player> &players) {
        if (players.find(n) == players.end()) {
            return;
        }
        players.erase(n);
        info._events.pushEvent(Events::playerDeath(n));
    });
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
                info._events.pushEvent(Events::playerEncant(i, X, Y));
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

    info._players.modify(
        [X, Y, success, &info](std::map<std::string, Player> &players) {
            for (auto i : players) {
                if (i.second._Xpos == X && i.second._Ypos == Y &&
                    i.second._incanting) {
                    i.second._incanting = false;
                    i.second._incanter = false;
                }
                info._events.pushEvent(
                    Events::playerEncantEnd(i.first, X, Y, success));
                for (auto const &pl : players) {
                    info.updatePlayerLevel(pl.second.getId());
                }
            }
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

    info._tiles.modify([&info, n, p, i](std::vector<std::vector<Tile>> &bd) {
        bd[p._Ypos][p._Xpos]._ressources.setRessourceAmmount(
            (Ressources::RessourcesIdx)i, 1);
        info._events.pushEvent(
            Events::playerDrop(p, (Ressources::RessourcesIdx)i));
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

    info._tiles.modify([&info, n, p, i](std::vector<std::vector<Tile>> &bd) {
        bd[p._Ypos][p._Xpos]._ressources.setRessourceAmmount(
            (Ressources::RessourcesIdx)i, -1);
        info._events.pushEvent(
            Events::playerTake(p, (Ressources::RessourcesIdx)i));
    });
}

void Handlers::PlayerEggLayer(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    std::string n;
    stream >> n;
    if (stream.fail()) {
        throw SerializeException("id");
    }
    info._players.modify([&info, n](std::map<std::string, Player> &p) {
        p.find(n)->second._islaying = true;
        info._events.pushEvent(Events::playerLayingEgg(p.find(n)->second));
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
                p.find(n)->second._islaying = false;
                return p.find(n)->second;
            });

        info._eggs.modify([e, n, X, Y, p](std::map<std::string, Egg> &eggs) {
            eggs.insert({e, {e, n, p._teamName, X, Y}});
        });
        info._events.pushEvent(Events::playerLayedEgg(p));
    } else {
        n.erase(0, 1);
        info._eggs.modify([e, n, X, Y](std::map<std::string, Egg> &eggs) {
            eggs.insert({e, {e, n, n, X, Y}});
        });
    }
    info._events.pushEvent(
        Events::EggCreation({.id = e, ._Xpos = X, ._Ypos = Y}));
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

    info._eggs.modify([&info, e, p](std::map<std::string, Egg> &eggs) {
        info._events.pushEvent(Events::EggBorn(eggs.find(e)->second));
        eggs.erase(e);
    });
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

    info._eggs.modify([&info, e, p](std::map<std::string, Egg> &eggs) {
        info._events.pushEvent(Events::EggDeath(eggs.find(e)->second));
        eggs.erase(e);
    });
}

void Handlers::TimeUnitSetter(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    double ss;
    stream >> ss;
    if (stream.fail()) {
        return;
    }
    info._timeUnit = ss;
}

void Handlers::ServerMessage(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    std::string ss;
    stream >> ss;
    if (stream.fail()) {
        return;
    }
    info._serverMessages.modify([ss](CircularBuffer &s) { s.push(ss); });
}

void Handlers::EndGame(GameInfo &info, Response &response) {
    std::stringstream stream(response.content);
    std::string ss;
    stream >> ss;
    if (stream.fail()) {
        return;
    }
    info._endGameString.modify([ss](std::string &s) { s = ss; });
    info._running = false;
}

void Handlers::UnknowCommand(GameInfo &info, Response &response) {
}

void Handlers::CommandParameter(GameInfo &info, Response &response) {
}
