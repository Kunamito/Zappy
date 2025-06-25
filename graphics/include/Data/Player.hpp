#pragma once

#include <map>
#include <sstream>
#include <string>

#include "CustomError.hpp"
#include "Data/Ressources.hpp"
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

    // Setters
    friend class Handlers;

    // getters
    bool isEncanting() {
        return _incanting;
    }

    int getPosX() const {
        return this->_Xpos;
    }

    int getPosY() const {
        return this->_Ypos;
    }

    Orientation getOrientation() const {
        return this->_orientation;
    }

    std::string getOrientationStr() const {
        return ORIENT_STR.find(this->_orientation)->second;
    }

    Ressources getInventory() const {
        return _inventory;
    }

    int getLevel() const {
        return _level;
    }

    std::string getTeamName() const {
        return _teamName;
    }

    std::string getId() const {
        return this->_id;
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
