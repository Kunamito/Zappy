/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Core
*/
#include "graphical/Core.hpp"

#include <optional>
#include <raylib.h>

#include <functional>
#include <iostream>
#include <memory>
#include <string>

#include "GameInfo.hpp"
#include "graphical/Cam.hpp"
#include "graphical/IRayLibObject.hpp"
#include "graphical/RayLibModel.hpp"
#include "graphical/Window.hpp"
#include "utils/Vector.hpp"

Core::Core(double width, double height, Math::Vector3D camPos, size_t framerate,
           GameInfo &infos)
    : window_(width, height, "", framerate),
      cam_(camPos, CAMERA_PERSPECTIVE, {0}), gameInfos_(infos) {
  models_.insert_or_assign("1", LoadModel("graphics/assets/3D/platform.glb"));
  int temp = 0;
  ModelAnimation *anims =
      LoadModelAnimations("graphics/assets/3D/robot.glb", &temp);
  std::vector<ModelAnimation> modelAnims(anims, anims + temp);
  animations_.insert_or_assign("2", std::make_pair(modelAnims, temp));
  objects_.push_back(std::make_unique<RayLibModel>(
      Math::Vector3D(0), std::ref(models_.at("1")),
      std::nullopt));
}

void Core::updateObjects(void) {
  if (!objects_.size())
    return;
  for (auto const &object : objects_) {
    object->draw();
    object->update();
  }
}

void Core::run(std::atomic<bool> &running) {
  while (this->window_.shouldClose() && running) {
    this->cam_.setMode(CAMERA_FREE);
    this->cam_.update();
    SetWindowTitle(std::to_string(GetFPS()).c_str());
    this->window_.startDrawing();
    this->window_.clear(WHITE);
    this->cam_.start3dMode();
    this->window_.drawGrid(40, 2.0f);
    this->updateObjects();
    std::optional<std::map<std::string, Player>> players =
        this->gameInfos_.get().getPlayers();
    if (players.has_value()) {
      std::cout << players.value().size() << std::endl;
    }
    this->cam_.end3dMode();
    this->window_.stopDrawing();
  }
}

Core::~Core() {}
