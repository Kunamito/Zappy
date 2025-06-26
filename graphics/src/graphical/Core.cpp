/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Core
*/

#include "graphical/Core.hpp"

#include <raylib.h>
#include <rlgl.h>

#include <cfloat>
#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <filesystem>
#include <format>
#include <functional>
#include <memory>
#include <optional>
#include <string>

#include "Data/Egg.hpp"
#include "Data/Ressources.hpp"
#include "Events.hpp"
#include "GameInfo.hpp"
#include "graphical/Cam.hpp"
#include "graphical/IRayLibObject.hpp"
#include "graphical/RayLibCube.hpp"
#include "graphical/RayLibModel.hpp"
#include "graphical/Window.hpp"
#include "imgui.h"
#include "rlImGui.h"
#include "utils/Vector.hpp"

Core::Core(double width, double height, Math::Vector3D camPos, size_t framerate,
           GameInfo &infos)
    : window_(width, height, "", framerate),
      cam_(camPos, CAMERA_PERSPECTIVE, {0}),
      gameInfos_(infos) {
    infos.updateMapSize();
    infos.updateTimeUnit();
    infos.updateAllTiles();
    infos.updateTeamNames();
    models_.insert_or_assign("1", LoadModel("graphics/assets/3D/robot.glb"));
    for (const auto &[_, name] : Ressources::names) {
        this->models_.insert_or_assign(
            name, LoadModel(("graphics/assets/3D/" + name + ".glb").c_str()));
    }
    int temp = 0;
    ModelAnimation *anims =
        LoadModelAnimations("graphics/assets/3D/robot.glb", &temp);
    std::vector<ModelAnimation> modelAnims(anims, anims + temp);
    animations_.insert_or_assign("2", std::make_pair(modelAnims, temp));
    this->fonts_.insert_or_assign("1", GetFontDefault());
    std::filesystem::path assetsPath =
        std::filesystem::current_path() / "graphics/assets/textures";
    for (const auto &entry : std::filesystem::directory_iterator(assetsPath)) {
        if (entry.path().extension() == ".png") {
            std::string name = entry.path().stem().string();
            this->textures_.insert_or_assign(
                name, LoadTexture(entry.path().string().c_str()));
        }
    }
    rlImGuiSetup(true);
    this->lastUpdate_ = std::chrono::high_resolution_clock::now();
}

void Core::updateRessource(size_t x, size_t y,
                        Ressources::RessourcesIdx ressource) {
    std::string objectId = std::format("ressource_{}_{}_{}",
                                       Ressources::names.at(ressource), x, y);
    size_t current = this->gameInfos_.get().getTilesLoc()[y][x].getRessources()[ressource];
    if (current > 0 && this->objects_.find(objectId) == this->objects_.end()) {
        objects_.insert_or_assign(
            objectId,
            std::make_unique<RayLibModel>(
                Math::Vector3D((x + Ressources::offset.at(ressource).x) *
                                   TILE_MULTIPLICATOR,
                               (objects_
                                    .at("platform_" + std::to_string(x) + "_" +
                                        std::to_string(y))
                                    ->getPos()
                                    .y +
                                TILE_MULTIPLICATOR / 2.) +
                                   1,
                               (y + Ressources::offset.at(ressource).z) *
                                   TILE_MULTIPLICATOR),
                std::ref(models_.at(Ressources::names.at(ressource))),
                std::nullopt, 10,
                (Math::Vector3D){ressource == Ressources::linemate ||
                                         ressource == Ressources::phiras
                                     ? (DEG2RAD * -90)
                                     : 0,
                                 0, 0},
                Math::Vector3D(
                    TILE_MULTIPLICATOR /
                    (30. + (ressource <= Ressources::linemate ? 120. : 0.)))));
    } else if (current == 0) {
        std::string objectId =
            std::format("ressource_{}_{}_{}",
                        Ressources::names.at(ressource),
                        x, y);
        if (this->gameInfos_.get()
                    .getTilesLoc()[y][x]
                    .getRessources()[ressource] == 0 &&
            this->objects_.find(objectId) != this->objects_.end()) {
            std::cout << "erase" << std::endl;
            this->objects_.erase(objectId);
        }
    }
}

void Core::updateTileRessources(size_t x, size_t y) {
    for (const auto &[key, _] : Ressources::names) {
        this->updateRessource(x, y, key);
    }
}

void Core::updateTilesRessources(size_t start, size_t end) {
    start = std::min((size_t)100, start);
    end = std::min((size_t)100, end);
    size_t globalSize = this->mapX_ * this->mapY_;

    for (size_t i = (start * globalSize) / 100;
        i < ((end * globalSize) / 100); i++) {
            this->updateTileRessources(i % this->mapX_, i / this->mapY_);
    }
}

void Core::updateMapRessources() {
    for (size_t y = 0; y < this->mapY_; y++) {
        for (size_t x = 0; x < this->mapX_; x++) {
            this->updateTileRessources(x, y);
        }
    }
}

void Core::updateMapSize(void) {
    int mapX = this->gameInfos_.get().getMapX();
    int mapY = this->gameInfos_.get().getMapY();
    if (this->mapX_ == mapX && this->mapY_ == mapY) return;
    this->mapX_ = mapX;
    this->mapY_ = mapY;
    this->heightMutliplcator_ =
        (TILE_MULTIPLICATOR * 2) * (this->mapX_ * this->mapY_) * 1 / 3000.;
    this->img_ = GenImagePerlinNoise(this->mapX_, this->mapY_, 50, 50, 4);
    for (size_t i = 0; i < gameInfos_.get().getMapX(); i++) {
        for (size_t j = 0; j < gameInfos_.get().getMapY(); j++) {
            std::string name =
                "platform_" + std::to_string(i) + "_" + std::to_string(j);
            if (objects_.find(name) != objects_.end()) continue;
            double height = ((GetImageColor(this->img_, i, j).r - (255. / 2)) /
                             (255. / 2)) *
                            this->heightMutliplcator_;
            std::string texture =
                (GetImageColor(this->img_, i, j).r < 80    ? "sand"
                 : GetImageColor(this->img_, i, j).r > 180 ? "stone"
                                                           : "grass");
            objects_.insert_or_assign(
                name,
                std::make_unique<RayLibCube>(
                    Math::Vector3D(i * TILE_MULTIPLICATOR, height,
                                   j * TILE_MULTIPLICATOR),
                    TILE_MULTIPLICATOR, std::ref(this->textures_.at(texture))));
            objects_.insert_or_assign(
                name + "_under",
                std::make_unique<RayLibCube>(
                    Math::Vector3D(i * TILE_MULTIPLICATOR,
                                   height - TILE_MULTIPLICATOR,
                                   j * TILE_MULTIPLICATOR),
                    TILE_MULTIPLICATOR, std::ref(this->textures_.at(texture))));
        }
    }
}

void Core::updateRessources(void) {
    const std::vector<std::vector<Tile>> tiles =
        this->gameInfos_.get().getTilesLoc();

    for (const auto &[key, value] : this->objects_) {
        if (key.find("ressource_") == std::string::npos) {
            continue;
        }
        Math::Vector3D rota = (Math::Vector3D){0, DEG2RAD * 8, 0};
        if (key.find("linemate") != std::string::npos ||
            key.find("phiras") != std::string::npos) {
            rota = (Math::Vector3D){0, 0, DEG2RAD * 8};
        }
        value->setRotation(value->getRotation() + rota);
    }
}

void Core::movePlayer(const std::string &key) {
    objects_.at(key)->setMoving(false);
    std::optional<Player> player = gameInfos_.get().getPlayer(key);
    if (!player.has_value()) return;
    Math::Vector3D nextPos(
        player.value().getPosX() * TILE_MULTIPLICATOR,
        objects_.at("platform_" +
                    std::to_string((int)player.value().getPosX()) + "_" +
                    std::to_string((int)player.value().getPosY()))
                ->getPos()
                .y +
            TILE_MULTIPLICATOR / 2.,
        player.value().getPosY() * TILE_MULTIPLICATOR);
    Math::Vector3D offset = nextPos - objects_.at(key)->getPos();
    if (offset.length() < 0.06) return;
    objects_.at(key)->setMoving(true);
    Math::Vector3D speed = offset / 70;
    objects_.at(key)->setPos(objects_.at(key)->getPos() + speed);
}

void Core::updatePlayers(void) {
    std::optional<std::map<std::string, Player>> players =
        this->gameInfos_.get().getPlayers();
    if (!players.has_value()) return;
    for (auto const &[key, player] : players.value()) {
        if (objects_.find(key) == objects_.end()) break;
        gameInfos_.get().updatePlayerPos(key);
    }
    for (auto const &[key, player] : players.value()) {
        if (objects_.find(key) == objects_.end()) break;
        movePlayer(key);
    }
}

void Core::rotatePlayer(const std::string &key) {
    std::optional<Player> player = gameInfos_.get().getPlayer(key);
    if (!player.has_value()) return;
    Math::Vector3D rotation = objects_.at(key)->getRotation();
    if (player.value().getOrientation() == Orientation::North)
        rotation.y = DEG2RAD * 180;
    else if (player.value().getOrientation() == Orientation::South)
        rotation.y = 0;
    else if (player.value().getOrientation() == Orientation::East)
        rotation.y = DEG2RAD * 270;
    else if (player.value().getOrientation() == Orientation::West)
        rotation.y = DEG2RAD * 90;
    objects_.at(key)->setRotation(rotation);
}

void Core::updateObjects(void) {
    if (!objects_.size()) return;
    for (auto const &[key, object] : objects_) {
        if ((this->cam_.getPos() - object->getPos()).length() >
            this->renderDistance_)
            continue;
        object->draw();
        object->update();
    }
}

void Core::disableCrossair(void) {
    if (IsKeyPressed(KEY_K)) {
        if (window_.isCrossair_()) {
            this->window_.setCrossair_(false);
            DisableCursor();
        } else {
            this->window_.setCrossair_(true);
            EnableCursor();
        }
    }
}

void Core::tacticMode(void) {
    if (this->cam_.getMoving()) {
        this->cam_.setMoving(false);
    }
    this->cam_.setMoving(true);
    this->cam_.setDestinationPos(Math::Vector3D(
        this->mapX_, this->mapX_ * this->mapY_ / 4., this->mapY_));
    this->cam_.setDestinationTarget(
        Math::Vector3D(this->mapX_, 0, this->mapY_));
}

void Core::handleKeyboard(void) {
    for (const auto &[key, function] : keyboardFunctions_) {
        if (IsKeyPressed(key)) {
            function();
        }
    }
}

void Core::handleMouse(void) {
    if (!this->window_.isCrossair_() ||
        !IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        return;

    ImGuiIO &io = ImGui::GetIO();
    if (io.WantCaptureMouse) {
        return;
    }
    Ray pickingRay = {0};
    RayCollision collision = {0};
    collision.distance = FLT_MAX;
    std::string hitObjectName("");

    for (const auto &[key, object] : objects_) {
        object->setColor(WHITE);
        pickingRay = GetMouseRay(GetMousePosition(), cam_.getCamera());
        RayCollision temp = GetRayCollisionBox(
            pickingRay,
            {Vector3(object->getPos().x - object->getScale().x / 2,
                     object->getPos().y - object->getScale().y / 2,
                     object->getPos().z - object->getScale().z / 2),
             Vector3(object->getPos().x + object->getScale().x / 2,
                     object->getPos().y + object->getScale().y / 2,
                     object->getPos().z + object->getScale().z / 2)});
        if (temp.hit && temp.distance < collision.distance) {
            hitObjectName = key;
            collision = temp;
        }
    }
    if (hitObjectName.empty()) {
        return;
    }

    objects_.at(hitObjectName)->setColor(LIGHTGRAY);
    if (hitObjectName.find("platform_") != std::string::npos) {
        selectedTile_.second =
            objects_.at(hitObjectName)->getPos().x / TILE_MULTIPLICATOR;
        selectedTile_.first =
            objects_.at(hitObjectName)->getPos().z / TILE_MULTIPLICATOR;
        return;
    }
    std::map<std::string, Player> players = gameInfos_.get().getPlayersLoc();
    if (players.find(hitObjectName) != players.end()) {
        selectedPlayer_ = hitObjectName;
        return;
    }
    std::map<std::string, Egg> eggs = gameInfos_.get().getEggsLoc();
    if (eggs.find(hitObjectName) != eggs.end()) {
        selectedEgg_ = hitObjectName;
        return;
    }
}

void Core::handleEvents(void) {
    Events events;

    while (gameInfos_.get()._events.getEvents(events)) {
        if (events.type == Events::PLAYER) {
            if (events.desc == Events::DESTUCTION) {
                objects_.erase(events.id);
            }
            if (events.desc == Events::CREATION) {
                objects_.insert_or_assign(
                    events.id,
                    std::make_unique<RayLibModel>(
                        Math::Vector3D(
                            events.tileX * TILE_MULTIPLICATOR,
                            objects_.at("platform_" +
                                        std::to_string(events.tileX) + "_" +
                                        std::to_string(events.tileY))
                                    ->getPos()
                                    .y +
                                TILE_MULTIPLICATOR / 2.,
                            events.tileY * TILE_MULTIPLICATOR),
                        std::ref(models_.at("1")),
                        std::ref(animations_.at("2").first), 10, 0,
                        Math::Vector3D(TILE_MULTIPLICATOR / 10.)));
            }
            if (events.desc == Events::ROTATION) {
                rotatePlayer(events.id);
            }
            if (events.customEvent == Events::TAKE_RESSOURCE || events.customEvent == Events::DROP_RESSOURCE) {
                this->updateRessource(events.tileX, events.tileY, events.ressource);
            }
        }
    }
}

void Core::serverCalls(void) {
    size_t deltaTime =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::high_resolution_clock::now() - this->lastUpdate_)
            .count();
    for (size_t i = 0; i < deltaTimeFunctions_.size(); ++i) {
        while (deltaTime >= deltaTimeFunctions_[i].second.second) {
            deltaTimeFunctions_[i].first();
            deltaTimeFunctions_[i].second.second +=
                deltaTimeFunctions_[i].second.first;
        }
    }
}

void Core::run(std::atomic<bool> &running) {
    this->updateMapSize();
    this->cam_.setMode(CAMERA_FREE);

    while (this->window_.shouldClose() && running) {
        if (this->window_.windowFocused() && !this->window_.isCrossair_())
            this->cam_.update();
        SetWindowTitle(std::to_string(GetFPS()).c_str());
        this->window_.startDrawing();
        this->window_.clear(WHITE);
        this->cam_.start3dMode();
        this->window_.drawGrid(40, 2.0f);
        this->updatePlayers();
        this->updateObjects();
        this->handleMouse();
        this->cam_.end3dMode();
        this->updateUI();
        this->window_.stopDrawing();
        this->handleKeyboard();
        this->handleEvents();
        this->serverCalls();
    }
}

Core::~Core() {
    rlImGuiShutdown();
}
