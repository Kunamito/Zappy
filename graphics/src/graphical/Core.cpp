/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Core
*/
#include "graphical/Core.hpp"

#include <cstddef>
#include <cstdlib>
#include <memory>
#include <optional>
#include <raylib.h>

#include <functional>
#include <string>

#include "GameInfo.hpp"
#include "graphical/Cam.hpp"
#include "graphical/IRayLibObject.hpp"
#include "graphical/RayLibCylinder.hpp"
#include "graphical/RayLibModel.hpp"
#include "graphical/Window.hpp"
#include "utils/Vector.hpp"

Core::Core(double width, double height, Math::Vector3D camPos, size_t framerate,
           GameInfo &infos)
    : window_(width, height, "", framerate),
      cam_(camPos, CAMERA_PERSPECTIVE, {0}), gameInfos_(infos) {
  infos.updateMapSize();
  models_.insert_or_assign("1", LoadModel("graphics/assets/3D/robot.glb"));
  int temp = 0;
  ModelAnimation *anims =
      LoadModelAnimations("graphics/assets/3D/robot.glb", &temp);
  std::vector<ModelAnimation> modelAnims(anims, anims + temp);
  animations_.insert_or_assign("2", std::make_pair(modelAnims, temp));
}

void Core::updateMapSize(void) {
  int mapX = this->gameInfos_.get().getMapX();
  int mapY = this->gameInfos_.get().getMapY();
  if (this->mapX_ == mapX && this->mapY_ == mapY)
    return;
  this->mapX_ = mapX;
  this->mapY_ = mapY;
  for (size_t i = 0; i < gameInfos_.get().getMapX(); i++) {
    for (size_t j = 0; j < gameInfos_.get().getMapY(); j++) {
      std::string name =
          "cylinder_" + std::to_string(i) + "_" + std::to_string(j);
      if (objects_.find(name) != objects_.end()) {
        objects_.at(name)->setPos(Math::Vector3D(i * 2.0f, 0.0f, j * 2.0f));
        continue;
      }
      objects_.insert_or_assign(
          name, std::make_unique<RayLibCylinder>(
                    Math::Vector3D(i * 2.0f, 0.0f, j * 2.0f), 1.0f, 1.0f, 32,
                    Color{(unsigned char)(std::rand() % 255),
                          (unsigned char)(std::rand() % 255),
                          (unsigned char)(std::rand() % 255),
                          (unsigned char)(std::rand() % 255)}));
    }
  }
}

void Core::movePlayer(const std::string &key) {
  std::optional<Player> player = gameInfos_.get().getPlayer(key);
  if (!player.has_value())
    return;
  std::cout << "player found in optional" << std::endl;
  Math::Vector3D pos = (player.value().getPosX(), 0, player.value().getPosY());
  if (pos == objects_.at(key)->getPos())
    return;
  std::cout << "Moving player " << key << " to "
            << pos << std::endl;
  objects_.at(key)->setPos(Math::Vector3D(pos.x * 1.1, pos.y, pos.z * 1.1));
}

void Core::updatePlayers(void) {
  std::optional<std::map<std::string, Player>> players =
      this->gameInfos_.get().getPlayers();
  if (!players.has_value())
    return;
  for (auto const &[key, player] : players.value()) {
    gameInfos_.get().updatePlayerPos(key);
  }
  for (auto const &[key, player] : players.value()) {
    if (objects_.find(key) == objects_.end()) {
      objects_.insert_or_assign(
          key,
          std::make_unique<RayLibModel>(
              Math::Vector3D(player.getPosX() * 2, 1, player.getPosY() * 2),
              std::ref(models_.at("1")), std::ref(animations_.at("2").first),
              10, 0, Math::Vector3D(0.2, 0.2, 0.2)));
    } else {
      std::cout << "player found" << std::endl;
      movePlayer(key);
    }
  }
}

void Core::updateObjects(void) {
  if (!objects_.size())
    return;
  for (auto const &[key, object] : objects_) {
    object->draw();
    object->update();
  }
}

void Core::run(std::atomic<bool> &running) {
  this->updateMapSize();

  while (this->window_.shouldClose() && running) {
    this->cam_.setMode(CAMERA_FREE);
    this->cam_.update();
    SetWindowTitle(std::to_string(GetFPS()).c_str());
    this->window_.startDrawing();
    this->window_.clear(WHITE);
    this->cam_.start3dMode();
    this->window_.drawGrid(40, 2.0f);
    this->updatePlayers();
    this->updateObjects();
    this->cam_.end3dMode();
    this->window_.stopDrawing();
  }
}

Core::~Core() {}
