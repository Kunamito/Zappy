#pragma once
#include <array>
#include <map>
#include <sstream>

#include "CustomError.hpp"
#include "utils/Vector.hpp"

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

    int getRessourceAmmount(RessourcesIdx ressource) const {
        return _ressources[ressource];
    }

    int operator[](RessourcesIdx index) {
        return _ressources[index];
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

    static inline const std::map<RessourcesIdx, std::string> names = {
        {Ressources::food, "food"},
        {Ressources::linemate, "linemate"},
        {Ressources::deraumere, "deraumere"},
        {Ressources::sibur, "sibur"},
        {Ressources::mendiane, "mendiane"},
        {Ressources::phiras, "phiras"},
        {Ressources::thystame, "thystame"},
    };

    static inline const std::map<RessourcesIdx, Math::Vector3D> offset = {
        {Ressources::food, {-0.2, 0, 0.3}},
        {Ressources::linemate, {0.2, 0, 0.4}},
        {Ressources::deraumere, {0.3, 0, 0.3}},
        {Ressources::sibur, {-0.3, 0, 0}},
        {Ressources::mendiane, {0.3, 0, 0}},
        {Ressources::phiras, {-0.2, 0, -0.3}},
        {Ressources::thystame, {0.2, 0, 0}},
    };

   private:
    std::array<int, 7> _ressources = {0, 0, 0, 0, 0, 0, 0};
};
