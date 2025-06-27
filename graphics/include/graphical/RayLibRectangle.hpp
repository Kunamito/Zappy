/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** RayLibRectangle
*/

#ifndef RAYLIBRECTANGLE_HPP_
#define RAYLIBRECTANGLE_HPP_

#include <functional>
#include <optional>

#include "graphical/ARayLibObject.hpp"
#include "raylib.h"
#include "utils/Vector.hpp"

class RayLibRectangle : public ARayLibObject {
   public:
    RayLibRectangle(Math::Vector3D pos, Math::Vector3D size,
                    std::optional<std::reference_wrapper<Texture>> texture,
                    Color color)
        : ARayLibObject(pos, 0, size, color), texture_(texture) {};

    void draw(void) override;
    void update(void) override {};

   private:
    std::optional<std::reference_wrapper<Texture>> texture_;
};

#endif /* !RAYLIBRECTANGLE_HPP_ */
