/*
** EPITECH PROJECT, 2025
** graphics
** File description:
** Core
*/

#ifndef CORE_HPP_
#define CORE_HPP_

#include <raylib.h>

#include <chrono>
#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "Data/Ressources.hpp"
#include "GameInfo.hpp"
#include "graphical/Cam.hpp"
#include "graphical/IRayLibObject.hpp"
#include "graphical/Window.hpp"
#include "utils/Vector.hpp"

#define TILE_MULTIPLICATOR 4

class Core {
   public:
    Core(double width, double height, Math::Vector3D camPos, size_t framerate,
         GameInfo &infos);
    ~Core();

    void setGameInfos(GameInfo &infos) {
        gameInfos_ = infos;
    }
    void run(std::atomic<bool> &running);

   private:
    void updateMapSize(void);
    void updateTileRessources(size_t x, size_t y);
    void updateMapRessources(void);
    void updateRessource(size_t x, size_t y,
                         Ressources::RessourcesIdx ressource);
    void updateEgg(size_t x, size_t y);
    void movePlayer(const std::string &key);
    void rotatePlayer(const std::string &key);
    void updatePlayers(void);
    void updateObjects(void);
    void updateRessources(void);
    void handleKeyboard(void);
    void handleMouse(void);
    void handleMouseWheel(void);
    void updateUI(void);
    void handleEvents(void);
    void serverCalls(void);

    void disableCrossair(void);
    void tacticMode(void);

    int mapX_ = 0;
    int mapY_ = 0;
    int renderDistance_ = 180;
    size_t tileUpdateCounter = 0;
    double heightMutliplcator_ = 0;
    std::reference_wrapper<GameInfo> gameInfos_;
    Window window_;
    Cam cam_;
    std::map<std::string, Model> models_;
    std::map<std::string, Texture2D> textures_;
    std::map<std::string, std::pair<std::vector<ModelAnimation>, int>>
        animations_;
    std::map<std::string, Font> fonts_;
    std::map<std::string, std::unique_ptr<IRayLibObject>> objects3D_;
    std::map<std::string, std::unique_ptr<IRayLibObject>> objects2D_;
    std::pair<int, int> selectedTile_ = {-1, -1};

    std::string selectedTeam_;
    std::string selectedPlayer_;
    std::string selectedEgg_;
    Image img_;
    std::chrono::time_point<std::chrono::high_resolution_clock> lastUpdate_;

    const std::map<KeyboardKey, std::function<void(void)>> keyboardFunctions_{
        {KEY_K, [this](void) { disableCrossair(); }},
        {KEY_I, [this](void) { tacticMode(); }}};

    struct DeltaTimeFunctions {
        std::function<void(void)> func;
        bool refresh;
        size_t cooldown;
        size_t current;
    };

    std::queue<std::string> toErase;

    std::vector<DeltaTimeFunctions> deltaTimeFunctions_{
        {[this](void) { this->gameInfos_.get().updateAllTiles(); }, true, 1000,
         1000},
        {[this](void) { this->updatePlayers(); }, false, 33, 33},
        {[this](void) {
             for (auto const &[key, player] :
                  this->gameInfos_.get().getPlayersLoc()) {
                 if (objects3D_.find(key) == objects3D_.end()) break;
                 gameInfos_.get().updatePlayerPos(key);
             }
         },
         false, 30, 30},

        {[this](void) { this->updateRessources(); }, false, 50, 50},
        {[this](void) { this->updateMapSize(); }, true, 3000, 3000},
        {[this](void) {
             if (selectedPlayer_ != "")
                 this->gameInfos_.get().updatePlayerInventory(selectedPlayer_);
         },
         true, 50, 50},
    };
};

#endif /* !CORE_HPP_ */
