/*
** EPITECH PROJECT, 2025
** graphics
** File description:
** RayLibObject
*/

#include "graphical/RayLibObject.hpp"
#include "graphical/Entity.hpp"
#include "raylib.h"

RayLibObject::RayLibObject(enum entityType type, Math::Vector3D pos,
                           Math::Vector3D rotation, Math::Vector3D scale) {
  this->type_ |= type;
  this->pos_ = pos;
  this->rotation_ = rotation;
  this->scale_ = scale;
}

RayLibObject::RayLibObject(enum entityType type, Math::Vector3D pos,
                           const std::string &modelPath,
                           const std::string &animPath, Math::Vector3D rotation,
                           Math::Vector3D scale) {
  this->type_ |= type;
  this->pos_ = pos;
  this->rotation_ = rotation;
  this->scale_ = scale;
  if (isType(CHARACTER)) {
    model_ = modelPath;
    animations_ = animPath;
  }
}

RayLibObject::RayLibObject(const RayLibObject &other) {
  this->type_ = other.type_;
  this->pos_ = other.pos_;
  this->rotation_ = other.rotation_;
  this->scale_ = other.scale_;
  if (isType(CHARACTER)) {
    model_ = other.model_;
    animations_ = other.animations_;
  }
}

RayLibObject::~RayLibObject() {}

void RayLibObject::update(void) {
  if (animations_ != "") {
    currentFrame_ = (currentFrame_ + 1) % frameCount_;
  }
}
