/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** RayLibCylinder
*/

#ifndef RAYLIBCYLINDER_HPP_
#define RAYLIBCYLINDER_HPP_

#include <raylib.h>

#include "graphical/ARayLibObject.hpp"
#include "utils/Vector.hpp"

class RayLibCylinder : public ARayLibObject {
public:
  RayLibCylinder(Math::Vector3D pos, float radius, float height, int slices = 3,
                 Color color = WHITE, Math::Vector3D rotation = 0)
      : ARayLibObject(pos, rotation, Math::Vector3D(radius, height, radius),
                      color),
        slices_(slices){};

  void update(void) override {};
  void draw(void) override {
    DrawCylinder(Vector3(pos_.x, pos_.y, pos_.z), width_, width_, height_,
                 slices_, color_);
  };

protected:
  int slices_;
};

#endif /* !RAYLIBCYLINDER_HPP_ */
