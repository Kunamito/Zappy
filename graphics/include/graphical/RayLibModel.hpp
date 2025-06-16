/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** RayLibModel
*/

#ifndef RAYLIBMODEL_HPP_
#define RAYLIBMODEL_HPP_

#include <chrono>
#include <functional>
#include <optional>

#include "graphical/ARayLibObject.hpp"
#include "raylib.h"

class RayLibModel : public ARayLibObject {
public:
  RayLibModel(Math::Vector3D pos, std::reference_wrapper<Model> model,
              std::optional<std::reference_wrapper<std::vector<ModelAnimation>>> animations,
              double framerate = 10, Math::Vector3D rotation = 0,
              Math::Vector3D size = 1);
  ~RayLibModel() = default;

  void update(void) override;
  void draw(void) override;

  std::reference_wrapper<Model> model_;
  std::optional<std::reference_wrapper<std::vector<ModelAnimation>>> animations_;

protected:
  int nbAnims_;
  double framerate;
  size_t frameCount_;
  size_t currentAnim_ = 0;
  size_t currentFrame_ = 0;
  std::chrono::time_point<std::chrono::high_resolution_clock> _lastUpdate;
};

#endif /* !RAYLIBMODEL_HPP_ */