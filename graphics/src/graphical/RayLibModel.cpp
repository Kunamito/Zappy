/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** RayLibModel
*/

#include <raylib.h>
#include <raymath.h>
#include <ctime>

#include "graphical/RayLibModel.hpp"


RayLibModel::RayLibModel(
    Math::Vector3D pos, std::reference_wrapper<Model> model,
    std::optional<std::reference_wrapper<std::vector<ModelAnimation>>> animations,
    double framerate, Math::Vector3D rotation, Math::Vector3D size)
    : ARayLibObject(pos, rotation, size), model_(model),
      animations_(animations), framerate(framerate) {
        if (animations_.has_value()) {
          this->nbAnims_ = animations_.value().get().size();
          this->frameCount_ = animations_.value().get().at(0).frameCount;
        }
  this->color_ = WHITE;
  this->_lastUpdate = std::chrono::high_resolution_clock::now();
}

void RayLibModel::update(void) {
  if (animations_.has_value()) {
    auto currentTime = std::chrono::high_resolution_clock::now();
    auto elapsedTime = std::chrono::duration_cast<std::chrono::milliseconds>(
                           currentTime - this->_lastUpdate)
                           .count();
    if (elapsedTime < (100 / this->framerate))
      return;
    this->_lastUpdate = currentTime;
    this->currentFrame_ = (this->currentFrame_ + 1) % this->frameCount_;
    UpdateModelAnimation(this->model_.get(),
                         this->animations_.value().get().at(this->currentAnim_),
                         this->currentFrame_);
    this->model_.get().transform = MatrixRotateXYZ(Vector3(this->rotation_.x, this->rotation_.y, this->rotation_.z));
    if (this->moving_) {
      this->currentAnim_ = (10 % nbAnims_);
    } else {
      this->currentAnim_ = 0;
    }
  }
}

void RayLibModel::draw(void) {
  std::cout << pos_ << std::endl;
  DrawModel(this->model_, Vector3(this->pos_.x, this->pos_.y, this->pos_.z),
            this->getScale().x, this->color_);
}
