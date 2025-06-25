/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** RayLibCube
*/

#ifndef RAYLIBCUBE_HPP_
#define RAYLIBCUBE_HPP_

#include <raylib.h>
#include <rlgl.h>

#include <functional>
#include <optional>

#include "graphical/ARayLibObject.hpp"
#include "utils/Vector.hpp"

void DrawCubeTexture(Texture2D texture, Vector3 position, float width,
                     float height, float length, Color color);

class RayLibCube : public ARayLibObject {
   public:
    RayLibCube(Math::Vector3D pos, float size,
               std::optional<std::reference_wrapper<Texture2D>> texture,
               Color color = WHITE, Math::Vector3D rotation = 0)
        : ARayLibObject(pos, rotation, Math::Vector3D(size), color),
          texture_(texture) {};
    ~RayLibCube() {};

    void update(void) override {};
    void draw(void) override;

   protected:
    std::optional<std::reference_wrapper<Texture2D>> texture_;
};

#endif /* !RAYLIBCUBE_HPP_ */
