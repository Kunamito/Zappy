#pragma once

#include <queue>

enum EventsType {
    PLAYER,
    ITEM,
};

enum EventsDescriptor {
    MOVEMENT,
    CREATION,
    DESTUCTION,
};

class Events {
   public:
    EventsType type;
    EventsDescriptor desc;
    int playerId;
    int tileX;
    int tileY;

    static Events playerMove(int x, int y, int id) {
        return {
            .type = PLAYER,
            .desc = MOVEMENT,
            .playerId = id,
            .tileX = x,
            .tileY = y,
        };
    }

    static Events playerDeath(int id) {
        return {
            .type = PLAYER,
            .desc = DESTUCTION,
            .playerId = id,
        };
    }

    static Events playerBorn(int id) {
        return {
            .type = PLAYER,
            .desc = CREATION,
            .playerId = id,
        };
    }
};

class EventsManager {
   public:
    bool getEvents(Events &ev);
    void pushEvent(Events ev);

   private:
    std::queue<Events> _events;
};

class EventHandler {
   public:
};
