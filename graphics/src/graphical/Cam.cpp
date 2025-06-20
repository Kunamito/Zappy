/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Cam
*/

#include "graphical/Cam.hpp"
#include "raylib.h"

Cam::Cam(Math::Vector3D pos, CameraProjection projection,
      Math::Vector3D target) : pos_(pos), projection_(projection), target_(target)
{
    cam.position = Vector3(pos.x, pos.y, pos.z);
    cam.target = Vector3(target.x, target.y, target.z);
    cam.up = {0, 1, 0};
    cam.fovy = fov_;
    cam.projection = projection;
}

Cam::~Cam()
{
    
}
