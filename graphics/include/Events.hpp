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
    STATE_CHANGE,
};

class Events {
   public:
    EventsType type;
    EventsDescriptor desc;
    int playerId = 0;
    int tileX = 0;
    int tileY = 0;
    bool isIncanting = 0;
    bool success = 0;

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
    static Events playerEncant(int id, int x, int y) {
        return {
            .type = PLAYER,
            .desc = STATE_CHANGE,
            .playerId = id,
            .tileX = x,
            .tileY = y,
            .isIncanting = true,
        };
    }
    static Events playerEncantEnd(int id, int x, int y, bool success) {
        return {
            .type = PLAYER,
            .desc = STATE_CHANGE,
            .playerId = id,
            .tileX = x,
            .tileY = y,
            .isIncanting = false,
            .success = success,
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
