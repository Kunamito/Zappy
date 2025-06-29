/*
** EPITECH PROJECT, 2025
** graphics
** File description:
** Entity
*/

#ifndef ENTITY_HPP_
#define ENTITY_HPP_

#include "utils/Vector.hpp"

class IEntity {
   public:
    IEntity() = default;
    ~IEntity() = default;

    virtual void setPos(Math::Vector3D pos) = 0;
    virtual void move(Math::Vector3D offset) = 0;
    virtual void setRotation(Math::Vector3D rotation) = 0;
    virtual void setScale(Math::Vector3D scale) = 0;
    virtual void setMoving(bool moving) = 0;
    virtual void setSpeed(Math::Vector3D speed) = 0;
    virtual void setDestination(Math::Vector3D vec) = 0;

    virtual Math::Vector3D getPos(void) const = 0;
    virtual Math::Vector3D getDestination(void) const = 0;
    virtual Math::Vector3D getRotation(void) const = 0;
    virtual Math::Vector3D getScale(void) const = 0;
    virtual bool isMoving(void) const = 0;
    virtual Math::Vector3D getSpeed(void) const = 0;
};

#endif /* !ENTITY_HPP_ */
