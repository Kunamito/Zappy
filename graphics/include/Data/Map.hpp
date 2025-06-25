#pragma once

#include "Data/Ressources.hpp"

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
