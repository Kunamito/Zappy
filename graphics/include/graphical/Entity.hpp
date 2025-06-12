/*
** EPITECH PROJECT, 2025
** graphics
** File description:
** Entity
*/

#ifndef ENTITY_HPP_
#define ENTITY_HPP_

#include "utils/Vector.hpp"

class Entity {
public:
  enum entityType {
    UNDEFINED = 0,
    CHARACTER = 1 << 1,
    STATIC_OBJECT = 1 << 2,
  };
  Entity() = default;
  Entity(Math::Vector3D pos, Math::Vector3D rotation = 0,
         Math::Vector3D scale = 1)
      : pos_(pos), rotation_(rotation), scale_(scale){};
  ~Entity() = default;

  void setType(enum entityType type) { this->type_ = type; }
  void addType(enum entityType type) { this->type_ |= type; }
  void setPos(Math::Vector3D pos) { this->pos_ = pos; }
  void setRotation(Math::Vector3D rotation) { this->rotation_ = rotation; }
  void setScale(Math::Vector3D scale) { this->scale_ = scale; }

  int getType(void) { return this->type_; }
  bool isType(enum entityType type) { return this->type_ & type; }
  Math::Vector3D getPos(void) { return this->pos_; }
  Math::Vector3D getRotation(void) { return this->rotation_; }
  Math::Vector3D getScale(void) { return this->scale_; }

protected:
  int type_ = 0;
  Math::Vector3D pos_;
  Math::Vector3D rotation_;
  Math::Vector3D scale_;
};

#endif /* !ENTITY_HPP_ */
