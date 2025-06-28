/*
** EPITECH PROJECT, 2025
** graphics
** File description:
** RayLibObject
*/

#ifndef RAYLIBOBJECT_HPP_
#define RAYLIBOBJECT_HPP_

#include <raylib.h>

#include "IEntity.hpp"

class IRayLibObject : public IEntity {
   public:
    IRayLibObject() = default;
    ~IRayLibObject() = default;

    virtual void setColor(Color color) = 0;

    virtual Color getColor(void) const = 0;
    virtual Color getBaseColor(void) const = 0;

    virtual void update(void) = 0;
    virtual void draw(void) = 0;
};

#endif /* !RAYLIBOBJECT_HPP_ */
