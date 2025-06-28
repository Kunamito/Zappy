/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** RayLibModel
*/

#include "graphical/RayLibModel.hpp"

#include <raylib.h>
#include <raymath.h>

RayLibModel::RayLibModel(
    Math::Vector3D pos, std::reference_wrapper<Model> model,
    std::optional<std::reference_wrapper<std::vector<ModelAnimation>>>
        animations,
    double framerate, Math::Vector3D rotation, Math::Vector3D size, Color color,
    std::map<size_t, std::function<void(RayLibModel &model, size_t time)>> map)
    : ARayLibObject(pos, rotation, size, color),
      annimationMap_(map),
      model_(model),
      animations_(animations),
      framerate(framerate) {
    if (animations_.has_value()) {
        this->nbAnims_ = animations_.value().get().size();
        this->frameCount_ = animations_.value().get().at(0).frameCount;
    }
    this->_lastUpdate = std::chrono::high_resolution_clock::now();
}

void RayLibModel::update(void) {
    if (animations_.has_value()) {
        auto currentTime = std::chrono::high_resolution_clock::now();
        auto elapsedTime =
            std::chrono::duration_cast<std::chrono::milliseconds>(
                currentTime - this->_lastUpdate)
                .count();
        auto AnnimationElapsedTime =
            std::chrono::duration_cast<std::chrono::milliseconds>(
                currentTime - this->_deltaAnnimation)
                .count();

        if (elapsedTime < (100 / this->framerate)) return;
        this->frameCount_ =
            this->animations_.value().get().at(this->currentAnim_).frameCount;
        this->_lastUpdate = currentTime;
        this->currentFrame_ = (this->currentFrame_ + 1) % this->frameCount_;
        UpdateModelAnimation(
            this->model_.get(),
            this->animations_.value().get().at(this->currentAnim_),
            this->currentFrame_);
        if (this->moving_) {
            this->currentAnim_ = (6 % nbAnims_);
        } else if (annimationMap_.find(currentAnim_) != annimationMap_.end()) {
            annimationMap_.at(currentAnim_)(*this, AnnimationElapsedTime);
        } else {
            this->currentAnim_ = 0;
        }
    }
    this->model_.get().transform = MatrixRotateXYZ(
        Vector3(this->rotation_.x, this->rotation_.y, this->rotation_.z));
}

void RayLibModel::draw(void) {
    DrawModel(this->model_, Vector3(this->pos_.x, this->pos_.y, this->pos_.z),
              this->getScale().x, this->color_);
}
