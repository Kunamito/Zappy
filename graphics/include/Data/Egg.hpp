#pragma once
#include <ostream>
#include <string>

struct Egg {
    std::string id;
    std::string playerid;
    std::string TeamName;
    int _Xpos;
    int _Ypos;

    friend std::ostream &operator<<(std::ostream &stream, const Egg &res) {
        stream << "playerid: " << res.playerid;
        stream << "TeamName: " << res.TeamName << std::endl;
        stream << "X: " << res._Xpos << std::endl;
        stream << "Y: " << res._Ypos << std::endl;
        return stream;
    }
};
