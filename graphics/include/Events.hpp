#pragma once

#include <string>

#include "Data/Egg.hpp"
#include "Data/Player.hpp"
#include "Data/Ressources.hpp"
#include "SafeQueue.hpp"

class Events {
   public:
    enum EventsType {
        NOEVENT,
        PLAYER,
        ITEM,
        EGG,
    };

    enum EventsDescriptor {
        NODESC,
        MOVEMENT,
        ROTATION,
        CREATION,
        DEATH,
        DESTUCTION,
        STATE_CHANGE,
        BROADCAST,
    };

    enum EventsPlayerCustom {
        LAYING_EGG = 0,
        LAYED_EGG = 1,
        DROP_RESSOURCE = 2,
        TAKE_RESSOURCE = 3,
        LEVEL_UP = 4,
        INCANTATION = 5,
    };

    EventsType type = NOEVENT;
    EventsDescriptor desc = NODESC;
    int customEvent = 0;
    std::string id = "";
    int tileX = 0;
    int tileY = 0;
    int oldTileX = 0;
    int oldTileY = 0;
    bool isIncanting = 0;
    bool success = 0;
    int level = 0;
    Orientation orientation;
    Orientation OldOrientation;
    Ressources::RessourcesIdx ressource;

    static Events playerLevelUp(Player const &p) {
        return {
            .type = PLAYER,
            .desc = STATE_CHANGE,
            .customEvent = LEVEL_UP,
            .id = p.getId(),
            .level = p.getLevel(),
        };
    }

    static Events playerLayingEgg(Player const &p) {
        return {
            .type = PLAYER,
            .desc = STATE_CHANGE,
            .customEvent = LAYING_EGG,
            .id = p.getId(),
        };
    }

    static Events playerLayedEgg(Player const &p) {
        return {
            .type = PLAYER,
            .desc = STATE_CHANGE,
            .customEvent = LAYED_EGG,
            .id = p.getId(),
        };
    }

    static Events EggCreation(Egg const &egg) {
        return {
            .type = EGG,
            .desc = CREATION,
            .id = egg.id,
            .tileX = egg._Xpos,
            .tileY = egg._Ypos,
        };
    }

    static Events EggDeath(Egg const &egg) {
        return {
            .type = EGG,
            .desc = DEATH,
            .id = egg.id,
            .tileX = egg._Xpos,
            .tileY = egg._Ypos,
        };
    }

    static Events EggBorn(Egg const &egg) {
        return {
            .type = EGG,
            .desc = DESTUCTION,
            .id = egg.id,
            .tileX = egg._Xpos,
            .tileY = egg._Ypos,
        };
    }

    static Events playerTake(Player const &p,
                             Ressources::RessourcesIdx ressource) {
        return {
            .type = PLAYER,
            .desc = STATE_CHANGE,
            .customEvent = TAKE_RESSOURCE,
            .id = p.getId(),
            .tileX = p.getPosX(),
            .tileY = p.getPosY(),
            .ressource = ressource,
        };
    }

    static Events playerDrop(Player const &p,
                             Ressources::RessourcesIdx ressource) {
        return {
            .type = PLAYER,
            .desc = STATE_CHANGE,
            .customEvent = DROP_RESSOURCE,
            .id = p.getId(),
            .tileX = p.getPosX(),
            .tileY = p.getPosY(),
            .ressource = ressource,
        };
    }

    static Events playerMove(Player const &p, int x, int y) {
        return {
            .type = PLAYER,
            .desc = MOVEMENT,
            .id = p.getId(),
            .tileX = x,
            .tileY = y,
            .oldTileX = p.getPosX(),
            .oldTileY = p.getPosY(),
        };
    }

    static Events playerRotate(Player const &p, Orientation newOrientation) {
        return {
            .type = PLAYER,
            .desc = ROTATION,
            .id = p.getId(),
            .orientation = newOrientation,
            .OldOrientation = p.getOrientation(),
        };
    }

    static Events playerDeath(std::string id) {
        return {
            .type = PLAYER,
            .desc = DESTUCTION,
            .id = id,
        };
    }

    static Events playerBorn(Player const &p) {
        return {
            .type = PLAYER,
            .desc = CREATION,
            .id = p.getId(),
            .tileX = p.getPosX(),
            .tileY = p.getPosY(),
            .level = p.getLevel(),
        };
    }
    static Events playerEncant(std::string id, int x, int y) {
        return {
            .type = PLAYER,
            .desc = STATE_CHANGE,
            .customEvent = INCANTATION,
            .id = id,
            .tileX = x,
            .tileY = y,
            .isIncanting = true,
        };
    }
    static Events playerEncantEnd(std::string id, int x, int y, bool success) {
        return {
            .type = PLAYER,
            .desc = STATE_CHANGE,
            .customEvent = INCANTATION,
            .id = id,
            .tileX = x,
            .tileY = y,
            .isIncanting = false,
            .success = success,
        };
    }
    static Events playerBroadcast(std::string id) {
        return {
            .type = PLAYER,
            .desc = BROADCAST,
            .id = id,
        };
    }
};

class EventsManager {
   public:
    bool getEvents(Events &ev);
    void pushEvent(Events ev);

   private:
    SafeQueue<Events> _events;
};
