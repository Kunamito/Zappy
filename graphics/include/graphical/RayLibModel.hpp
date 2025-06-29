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
#include <map>
#include <optional>

#include "graphical/ARayLibObject.hpp"
#include "raylib.h"

class RayLibModel : public ARayLibObject {
   public:
    RayLibModel(
        Math::Vector3D pos, std::reference_wrapper<Model> model,
        std::optional<std::reference_wrapper<std::vector<ModelAnimation>>>
            animations = std::nullopt,
        double framerate = 10, Math::Vector3D rotation = 0,
        Math::Vector3D size = 1, Color color = WHITE,
        std::map<size_t, std::function<void(RayLibModel &model, size_t time)>>
            map = {});

    void update(void) override;
    void setAnnimation(size_t i) {
        if (i != currentAnim_) {
            std::cout << "reset" << std::endl;
            currentAnim_ = i;
            currentFrame_ = 0;
        }
        this->_deltaAnnimation = std::chrono::high_resolution_clock::now();
    };
    void draw(void) override;

    Model model_;
    std::optional<std::reference_wrapper<std::vector<ModelAnimation>>>
        animations_;

   protected:
    std::map<size_t, std::function<void(RayLibModel &model, size_t time)>>
        annimationMap_;
    int nbAnims_;
    double framerate;
    size_t frameCount_;
    size_t currentAnim_ = 0;
    size_t currentFrame_ = 0;
    std::chrono::time_point<std::chrono::high_resolution_clock> _lastUpdate;
    std::chrono::time_point<std::chrono::high_resolution_clock>
        _deltaAnnimation;
};

#endif /*C !RAYLIBMODEL_HPP_ */
