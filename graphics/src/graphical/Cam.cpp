/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Cam
*/

#include "graphical/Cam.hpp"
#include <cstddef>
#include <iostream>

#include "raylib.h"
#include "utils/Vector.hpp"

Cam::Cam(Math::Vector3D pos, CameraProjection projection, Math::Vector3D target)
    : pos_(pos), projection_(projection), target_(target) {
    this->cam.position = Vector3(pos.x, pos.y, pos.z);
    this->cam.target = Vector3(target.x, target.y, target.z);
    this->cam.up = {0, 1, 0};
    this->cam.fovy = fov_;
    this->cam.projection = projection;
}

void Cam::update(void) {
    if (this->moving_) {
        Math::Vector3D offset = this->destinationPos_ - this->pos_;
        Math::Vector3D rotationOffset =
            this->destinationTarget_ - this->target_;
        if (offset.length() < 0.06) {
            this->moving_ = false;
            return;
        }
        Math::Vector3D speed = offset / 50;
        Math::Vector3D rotationSpeed = rotationOffset / 50;
        this->cam.position = Vector3(this->cam.position.x + speed.x,
                                     this->cam.position.y + speed.y,
                                     this->cam.position.z + speed.z);
        this->cam.target = Vector3(this->cam.target.x + rotationSpeed.x,
                                   this->cam.target.y + rotationSpeed.y,
                                   this->cam.target.z + rotationSpeed.z);
        this->cam.up = {0, 1.5, 0};
    }
    Vector3 forward = {0};

    UpdateCamera(&this->cam, this->mode_);
    if (IsKeyDown(KEY_W)) {
        forward.x += CAM_SPEED;
    }
    if (IsKeyDown(KEY_S)) {
        forward.x -= CAM_SPEED;
    }
    if (IsKeyDown(KEY_A)) {
        forward.y -= CAM_SPEED;
    }
    if (IsKeyDown(KEY_D)) {
        forward.y += CAM_SPEED;
    }
    if (IsKeyDown(KEY_LEFT_CONTROL)) {
        forward.z -= CAM_SPEED;
    }
    if (IsKeyDown(KEY_SPACE)) {
        forward.z += CAM_SPEED;
    }
    UpdateCameraPro(&this->cam, forward, {0}, 0);
    this->pos_ = Math::Vector3D(this->cam.position.x, this->cam.position.y,
                                this->cam.position.z);
    this->target_ = Math::Vector3D(this->cam.target.x, this->cam.target.y,
                                   this->cam.target.z);
};

Cam::~Cam() {
}
