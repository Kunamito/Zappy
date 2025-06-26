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
    this->cam3D.position = Vector3(pos.x, pos.y, pos.z);
    this->cam3D.target = Vector3(target.x, target.y, target.z);
    this->cam3D.up = {0, 1, 0};
    this->cam3D.fovy = fov_;
    this->cam3D.projection = projection;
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
        this->cam3D.position = Vector3(this->cam3D.position.x + speed.x,
                                       this->cam3D.position.y + speed.y,
                                       this->cam3D.position.z + speed.z);
        this->cam3D.target = Vector3(this->cam3D.target.x + rotationSpeed.x,
                                     this->cam3D.target.y + rotationSpeed.y,
                                     this->cam3D.target.z + rotationSpeed.z);
        this->cam3D.up = {0, 1.5, 0};
    }
    Vector3 forward = {0};

    UpdateCamera(&this->cam3D, this->mode_);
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
    if (IsKeyDown(KEY_LEFT)) {
    }
    if (IsKeyDown(KEY_RIGHT)) {
    }
    if (IsKeyDown(KEY_UP)) {
    }
    if (IsKeyDown(KEY_DOWN)) {
    }
    UpdateCameraPro(&this->cam3D, forward, {0}, 0);
    this->pos_ = Math::Vector3D(this->cam3D.position.x, this->cam3D.position.y,
                                this->cam3D.position.z);
    this->target_ = Math::Vector3D(this->cam3D.target.x, this->cam3D.target.y,
                                   this->cam3D.target.z);
};

Cam::~Cam() {
}
