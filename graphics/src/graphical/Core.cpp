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
#include <iostream>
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
#include "graphical/RayLibRectangle.hpp"
#include "graphical/Window.hpp"
#include "imgui.h"
#include "rlImGui.h"
#include "utils/Vector.hpp"

static inline const std::map<Ressources::RessourcesIdx, Math::Vector3D>
    RessourcesSize = {
        {Ressources::food, {TILE_MULTIPLICATOR / 150., 0, 0}},
        {Ressources::linemate, {TILE_MULTIPLICATOR / 150., 0, 0}},
        {Ressources::deraumere, {TILE_MULTIPLICATOR / 30., 0, 0}},
        {Ressources::sibur, {TILE_MULTIPLICATOR / 30., 0, 0}},
        {Ressources::mendiane, {TILE_MULTIPLICATOR / 30., 0, 0}},
        {Ressources::phiras, {TILE_MULTIPLICATOR / 30., 0, 0}},
        {Ressources::thystame, {TILE_MULTIPLICATOR / 30., 0, 0}},
};

static inline const std::map<Ressources::RessourcesIdx, Math::Vector3D>
    RessourcesRotation = {
        {Ressources::food, {0, 0, 0}},
        {Ressources::linemate, {DEG2RAD * -90, 0, 0}},
        {Ressources::deraumere, {0, 0, 0}},
        {Ressources::sibur, {0, 0, 0}},
        {Ressources::mendiane, {0, 0, 0}},
        {Ressources::phiras, {DEG2RAD * -90, 0, 0}},
        {Ressources::thystame, {0, 0, 0}},
};

Core::Core(double width, double height, Math::Vector3D camPos, size_t framerate,
           GameInfo &infos)
    : window_(width, height, "", framerate),
      cam_(camPos, CAMERA_PERSPECTIVE, {0}),
      gameInfos_(infos) {
    models_.insert_or_assign("1", LoadModel("graphics/assets/3D/robot.glb"));
    models_.insert_or_assign("egg", LoadModel("graphics/assets/3D/egg.glb"));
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
                                       Ressources::names.at(ressource), y, x);
    size_t current =
        this->gameInfos_.get().getTilesLoc()[y][x].getRessources()[ressource];
    if (current > 0 &&
        this->objects3D_.find(objectId) == this->objects3D_.end()) {
        objects3D_.insert_or_assign(
            objectId,
            std::make_unique<RayLibModel>(
                Math::Vector3D((y + Ressources::offset.at(ressource).x) *
                                   TILE_MULTIPLICATOR,
                               (this->objects3D_
                                    .at("platform_" + std::to_string(y) + "_" +
                                        std::to_string(x))
                                    ->getPos()
                                    .y +
                                TILE_MULTIPLICATOR / 2.) +
                                   1,
                               (x + Ressources::offset.at(ressource).z) *
                                   TILE_MULTIPLICATOR),
                std::ref(models_.at(Ressources::names.at(ressource))),
                std::nullopt, 10, RessourcesRotation.at(ressource),
                RessourcesSize.at(ressource)));
    } else if (current == 0) {
        std::string objectId = std::format(
            "ressource_{}_{}_{}", Ressources::names.at(ressource), y, x);
        if (this->gameInfos_.get()
                    .getTilesLoc()[y][x]
                    .getRessources()[ressource] == 0 &&
            this->objects3D_.find(objectId) != this->objects3D_.end()) {
            this->toErase.push(objectId);
        }
    }
}

void Core::updateTileRessources(size_t x, size_t y) {
    for (const auto &[key, _] : Ressources::names) {
        this->updateRessource(x, y, key);
    }
}

void Core::updateMapRessources() {
    for (size_t i = 0; i < 10; i++) {
        this->updateTileRessources(this->tileUpdateCounter % this->mapX_,
                                   this->tileUpdateCounter / this->mapX_);
        this->tileUpdateCounter =
            (this->tileUpdateCounter + 1) % (this->mapX_ * this->mapY_);
    }
}

void Core::updateMapSize(void) {
    this->mapX_ = this->gameInfos_.get().getMapX();
    this->mapY_ = this->gameInfos_.get().getMapY();
    if (this->mapX_ > 0 && this->mapY_ > 0 &&
        this->objects3D_.find("platform_0_0") != this->objects3D_.end())
        return;
    this->heightMutliplcator_ =
        (TILE_MULTIPLICATOR * 2) * (this->mapX_ * this->mapY_) * 1 / 3000.;
    this->img_ = GenImagePerlinNoise(this->mapY_, this->mapX_, 50, 50, 4);
    for (size_t y = 0; y < gameInfos_.get().getMapY(); y++) {
        for (size_t x = 0; x < gameInfos_.get().getMapX(); x++) {
            std::string name =
                "platform_" + std::to_string(y) + "_" + std::to_string(x);
            if (objects3D_.find(name) != objects3D_.end()) continue;
            double height = ((GetImageColor(this->img_, y, x).r - (255. / 2)) /
                             (255. / 2)) *
                            this->heightMutliplcator_;
            std::string texture =
                (GetImageColor(this->img_, y, x).r < 80 ? "water"
                 : GetImageColor(this->img_, y, x).r > 180
                     ? (rand() % 10 == 1) ? "iron" : "stone"
                     : "grass");
            objects3D_.insert_or_assign(
                name,
                std::make_unique<RayLibCube>(
                    Math::Vector3D(y * TILE_MULTIPLICATOR, height,
                                   x * TILE_MULTIPLICATOR),
                    TILE_MULTIPLICATOR, std::ref(this->textures_.at(texture))));
            objects3D_.insert_or_assign(
                name + "_under",
                std::make_unique<RayLibCube>(
                    Math::Vector3D(y * TILE_MULTIPLICATOR,
                                   height - TILE_MULTIPLICATOR,
                                   x * TILE_MULTIPLICATOR),
                    TILE_MULTIPLICATOR, std::ref(this->textures_.at(texture))));
            objects2D_.insert_or_assign(
                name, std::make_unique<RayLibRectangle>(
                          Math::Vector3D(y * TILE_MULTIPLICATOR,
                                         x * TILE_MULTIPLICATOR, 0),
                          Math::Vector3D(TILE_MULTIPLICATOR),
                          std::ref(this->textures_.at(texture)), WHITE));
        }
    }
}

void Core::updateRessources(void) {
    const std::vector<std::vector<Tile>> tiles =
        this->gameInfos_.get().getTilesLoc();

    for (const auto &[key, value] : this->objects3D_) {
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
    objects3D_.at(key)->setMoving(false);
    std::optional<Player> player = gameInfos_.get().getPlayer(key);
    if (!player.has_value()) return;
    objects3D_.at(key)->setDestination(Math::Vector3D(
        player.value().getPosY() * TILE_MULTIPLICATOR,
        objects3D_
                .at("platform_" +
                    std::to_string((int)player.value().getPosY()) + "_" +
                    std::to_string((int)player.value().getPosX()))
                ->getPos()
                .y +
            TILE_MULTIPLICATOR / 2.,
        player.value().getPosX() * TILE_MULTIPLICATOR));

    Math::Vector3D offset =
        objects3D_.at(key)->getDestination() - objects3D_.at(key)->getPos();
    if (std::abs(offset.length()) <= TILE_MULTIPLICATOR / 5. ||
        std::abs(offset.length()) >= TILE_MULTIPLICATOR * 5.) {
        objects3D_.at(key)->setSpeed(0);
        objects3D_.at(key)->setPos(objects3D_.at(key)->getDestination());
        return;
    }
    objects3D_.at(key)->setMoving(true);
<<<<<<< HEAD
    if (objects3D_.at(key)->getSpeed() == 0) {
        float speedDivisor = 50 * (15.0f / gameInfos_.get().getSpeed());
        objects3D_.at(key)->setSpeed(offset / speedDivisor);
    }
=======
    if (objects3D_.at(key)->getSpeed() == 0)
<<<<<<< HEAD
        objects3D_.at(key)->setSpeed((offset / 1000) * this->gameInfos_.get().getSpeed());
>>>>>>> 1fae63a856019226e15885e2c561e9c60d77947b
=======
        objects3D_.at(key)->setSpeed((offset / 400) *
                                     this->gameInfos_.get().getSpeed());
>>>>>>> 5c229557b7b8bd0ab50f4e83c5b9c157ffd46526
    objects3D_.at(key)->setPos(objects3D_.at(key)->getPos() +
                               objects3D_.at(key)->getSpeed());
}

void Core::updatePlayers(void) {
    std::optional<std::map<std::string, Player>> players =
        this->gameInfos_.get().getPlayers();
    if (!players.has_value()) return;
    for (auto const &[key, player] : players.value()) {
        if (objects3D_.find(key) == objects3D_.end()) break;
        movePlayer(key);
    }
}

void Core::rotatePlayer(const std::string &key) {
    std::optional<Player> player = gameInfos_.get().getPlayer(key);
    if (!player.has_value()) return;
    Math::Vector3D rotation = objects3D_.at(key)->getRotation();
    if (player.value().getOrientation() == Orientation::East)
        rotation.y = DEG2RAD * 180;
    else if (player.value().getOrientation() == Orientation::West)
        rotation.y = 0;
    else if (player.value().getOrientation() == Orientation::North)
        rotation.y = DEG2RAD * 270;
    else if (player.value().getOrientation() == Orientation::South)
        rotation.y = DEG2RAD * 90;
    objects3D_.at(key)->setRotation(rotation);
}

void Core::updateObjects(void) {
    if (objects3D_.empty() && objects2D_.empty()) return;

    for (auto const &[key, object] :
         this->cam_.getType() == Cam::Cam3D ? objects3D_ : objects2D_) {
        if ((this->cam_.getPos() - object->getPos()).length() >
                this->renderDistance_ &&
            this->cam_.getType() == Cam::Cam3D)
            continue;
        object->update();
        object->draw();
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
    std::cout << this->cam_.getType() << std::endl;
    if (this->cam_.getType() == Cam::Cam2D) {
        this->cam_.setType(Cam::Cam3D);
        return;
    }
    this->cam_.setType(Cam::Cam2D);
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
    Rectangle boxcollision = {0};
    collision.distance = FLT_MAX;
    std::string hitObjectName("");
    Vector2 mousePos = GetMousePosition();

    if (this->cam_.getType() == Cam::Cam2D) {
        for (const auto &[key, object] : objects2D_) {
            object->setColor(object->getBaseColor());
            if (CheckCollisionRecs(
                    {mousePos.x, mousePos.y, 1, 1},
                    {(float)object->getPos().x, (float)object->getPos().y,
                     (float)object->getScale().x,
                     (float)object->getScale().y})) {
                hitObjectName = key;
            }
        }
    } else {
        for (const auto &[key, object] : objects3D_) {
            object->setColor(object->getBaseColor());
            pickingRay = GetMouseRay(mousePos, cam_.getCamera());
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
    }
    if (hitObjectName.empty()) {
        return;
    }
    if (this->cam_.getType() == Cam::Cam2D)
        objects2D_.at(hitObjectName)->setColor(LIGHTGRAY);
    else
        objects3D_.at(hitObjectName)->setColor(LIGHTGRAY);

    objects3D_.at(hitObjectName)->setColor(LIGHTGRAY);
    if (hitObjectName.find("platform_") != std::string::npos) {
        selectedTile_.second =
            objects3D_.at(hitObjectName)->getPos().z / TILE_MULTIPLICATOR;
        selectedTile_.first =
            objects3D_.at(hitObjectName)->getPos().x / TILE_MULTIPLICATOR;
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

void Core::handleMouseWheel(void) {
    float delta = GetMouseWheelMove();
    if (!delta || objects2D_.empty()) return;

    for (auto &[key, object] : objects2D_) {
        int i = object->getPos().x / object->getScale().x;
        int j = object->getPos().y / object->getScale().y;
        if (delta > 0) {
            object->setScale(object->getScale() + 1);
            object->setPos(Math::Vector3D(i * object->getScale().x,
                                          j * object->getScale().y, 0));
        } else {
            object->setScale(std::max(Math::Vector3D(TILE_MULTIPLICATOR),
                                      object->getScale() - 1));
            object->setPos(Math::Vector3D(i * object->getScale().x,
                                          j * object->getScale().y, 0));
        }
    }
}

void Core::handleEvents(void) {
    Events events;

    while (gameInfos_.get()._events.getEvents(events)) {
        if (events.type == Events::PLAYER) {
            if (events.desc == Events::CREATION) {
                objects3D_.insert(std::make_pair(
                    events.id,
                    std::make_unique<RayLibModel>(
                        Math::Vector3D(
                            events.tileY * TILE_MULTIPLICATOR,
                            objects3D_
                                    .at("platform_" +
                                        std::to_string(events.tileY) + "_" +
                                        std::to_string(events.tileX))
                                    ->getPos()
                                    .y +
                                TILE_MULTIPLICATOR / 2.,
                            events.tileX * TILE_MULTIPLICATOR),
                        std::ref(models_.at("1")),
                        std::ref(animations_.at("2").first), 10, 0,
                        Math::Vector3D(TILE_MULTIPLICATOR / 10.), WHITE,
                        std::map<size_t,
                                 std::function<void(RayLibModel &, size_t)>>{
                            std::make_pair(1,
                                           [this, events](RayLibModel &model,
                                                          size_t time) {
                                               if (time > 900) {
                                                   this->toErase.push(
                                                       events.id);
                                               }
                                           }),
                            std::make_pair(12,
                                           [this, events](RayLibModel &model,
                                                          size_t time) {
                                               if (time >
                                                   7000 / this->gameInfos_.get()
                                                              .getSpeed()) {
                                                   model.setAnnimation(2);
                                               }
                                           }),
                            std::make_pair(3, [](RayLibModel &, size_t) {}),
                        })));

                this->rotatePlayer(events.id);
                objects3D_.at(events.id)->setScale(0.4 + (events.level / 6.));
            }
            if (events.desc == Events::ROTATION) {
                rotatePlayer(events.id);
            }
            if (events.customEvent == Events::TAKE_RESSOURCE ||
                events.customEvent == Events::DROP_RESSOURCE) {
                this->updateRessource(events.tileX, events.tileY,
                                      events.ressource);
            }
            if (events.desc == Events::DEATH ||
                events.desc == Events::DESTUCTION) {
                if (this->selectedPlayer_ == events.id) {
                    this->selectedPlayer_ = "";
                }
                RayLibModel &p = *dynamic_cast<RayLibModel *>(
                    this->objects3D_.at(events.id).get());
                p.setAnnimation(1);
            }
            if (events.customEvent == Events::LEVEL_UP) {
                objects3D_.at(events.id)->setScale(0.4 + (events.level / 6.));
            }
            if (events.desc == Events::BROADCAST) {
                std::cout << "HEY" << std::endl;
                RayLibModel &p = *dynamic_cast<RayLibModel *>(
                    this->objects3D_.at(events.id).get());
                p.setAnnimation(12);
            }
            if (events.customEvent == Events::INCANTATION) {
                std::cout << "putain de fdp de merde: " << events.isIncanting
                          << std::endl;
                RayLibModel &p = *dynamic_cast<RayLibModel *>(
                    this->objects3D_.at(events.id).get());
                p.setAnnimation(events.isIncanting ? 3 : 2);
            }
        }
        if (events.type == Events::EGG) {
            std::string egg_id =
                std::format("egg_{}_{}", events.tileY, events.tileX);
            if (events.desc == Events::CREATION &&
                this->objects3D_.find(egg_id) == objects3D_.end()) {
                objects3D_.insert(
                    {egg_id,
                     std::make_unique<RayLibModel>(
                         Math::Vector3D(
                             {(double)events.tileY * TILE_MULTIPLICATOR,
                              (this->objects3D_
                                   .at("platform_" +
                                       std::to_string(events.tileY) + "_" +
                                       std::to_string(events.tileX))
                                   ->getPos()
                                   .y +
                               TILE_MULTIPLICATOR / 2.) +
                                  1.43,
                              (double)events.tileX * TILE_MULTIPLICATOR}),
                         std::ref(models_.at("egg")), std::nullopt, 1, 0, 0.1,
                         ORANGE)});
            }
            if ((events.desc == Events::DESTUCTION ||
                 events.desc == Events::DEATH)) {
                if (this->selectedEgg_ == events.id) {
                    this->selectedEgg_ = "";
                }
                if (!gameInfos_.get().eggExists(events.tileY, events.tileX)) {
                    this->toErase.push(egg_id);
                }
            }
        }
    }
}
void Core::updateEgg(size_t x, size_t y) {
}

void Core::serverCalls(void) {
    size_t deltaTime =
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::high_resolution_clock::now() - this->lastUpdate_)
            .count();
    for (size_t i = 0; i < deltaTimeFunctions_.size(); ++i) {
        if (deltaTimeFunctions_[i].refresh) {
            if (deltaTime >= deltaTimeFunctions_[i].current) {
                deltaTimeFunctions_[i].func();
                deltaTimeFunctions_[i].current =
                    deltaTime + deltaTimeFunctions_[i].cooldown;
            }
        } else {
            while (deltaTime >= deltaTimeFunctions_[i].current) {
                deltaTimeFunctions_[i].func();
                deltaTimeFunctions_[i].current +=
                    deltaTimeFunctions_[i].cooldown;
            }
        }
    }
}

void Core::run(std::atomic<bool> &running) {
    this->updateMapSize();
    this->cam_.setMode(CAMERA_FREE);

    while (this->window_.shouldClose() && running) {
        this->cam_.updatePos();
        if (this->window_.windowFocused() && !this->window_.isCrossair_())
            this->cam_.update();
        SetWindowTitle(std::to_string(GetFPS()).c_str());
        this->window_.startDrawing();
        this->window_.clear({120, 167, 255});
        this->cam_.startMode();
        this->updateObjects();
        this->updateMapRessources();
        this->handleMouse();
        this->handleMouseWheel();
        this->cam_.endMode();
        this->updateUI();
        this->window_.stopDrawing();
        this->handleKeyboard();
        this->handleEvents();
        this->serverCalls();
        while (!this->toErase.empty()) {
            this->objects3D_.erase(this->toErase.front());
            this->toErase.pop();
        }
    }
}

Core::~Core() {
    rlImGuiShutdown();
}
