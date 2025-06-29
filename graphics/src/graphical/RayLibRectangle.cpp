/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** RayLibRectangle
*/

#include "graphical/RayLibRectangle.hpp"

#include <algorithm>

#include "raylib.h"

static bool compareColor(Color color1, Color color2) {
    if (color1.a != color2.a)
        return false;
    if (color1.r != color2.r)
        return false;
    if (color1.g != color2.g)
        return false;
    if (color1.b != color2.b)
        return false;
    return true;
}

void RayLibRectangle::draw(void) {
    if (this->texture_.has_value() && compareColor(this->color_, WHITE)) {
        return DrawTexturePro(this->texture_.value().get(), {16, 0, 16, 16},
                       {(float)this->pos_.x, (float)this->pos_.y,
                        (float)this->width_, (float)this->height_},
                       {0}, this->rotation_.y, this->color_);
    }
    DrawRectangle(this->pos_.x, this->pos_.y, this->width_, this->height_,
                  this->color_);
}
