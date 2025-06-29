/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** ARayLibObject
*/

#ifndef ARAYLIBOBJECT_HPP_
#define ARAYLIBOBJECT_HPP_
#include <raylib.h>

#include "graphical/IRayLibObject.hpp"
#include "utils/Vector.hpp"

class ARayLibObject : public IRayLibObject {
   public:
    ARayLibObject() = default;
    ARayLibObject(Math::Vector3D pos, Math::Vector3D rotation = 0,
                  Math::Vector3D size = 1, Color color = WHITE)
        : pos_(pos),
          rotation_(rotation),
          width_(size.x),
          height_(size.y),
          lenght_(size.z),
          color_(color),
          BaseColor_(color) {};
    virtual ~ARayLibObject() = default;

    void setPos(Math::Vector3D pos) override {
        this->pos_ = pos;
    };
    void move(Math::Vector3D offset) override {
        this->pos_ += offset;
    }
    void setRotation(Math::Vector3D rotation) override {
        this->rotation_ = rotation;
    };
    void setScale(Math::Vector3D scale) override {
        this->width_ = scale.x;
        this->height_ = scale.y;
        this->lenght_ = scale.z;
    };

    void setColor(Color color) override {
        this->color_ = color;
    }
    void setMoving(bool moving) override {
        this->moving_ = moving;
    };
    void setSpeed(Math::Vector3D speed) override {
        this->speed_ = speed;
    }

    void setDestination(Math::Vector3D vec) override {
        destination_ = vec;
    }
    Math::Vector3D getDestination(void) const override {
        return destination_;
    }

    Math::Vector3D getPos(void) const override {
        return this->pos_;
    };
    Math::Vector3D getRotation(void) const override {
        return this->rotation_;
    };
    Math::Vector3D getScale(void) const override {
        return Math::Vector3D(width_, height_, lenght_);
    };
    Color getBaseColor(void) const override {
        return this->BaseColor_;
    }
    Color getColor(void) const override {
        return this->color_;
    }
    bool isMoving(void) const override {
        return this->moving_;
    };
    Math::Vector3D getSpeed(void) const override {
        return this->speed_;
    }

   protected:
    Math::Vector3D pos_;
    Math::Vector3D rotation_;
    Math::Vector3D speed_;
    Math::Vector3D destination_;
    Color color_;
    Color BaseColor_;
    double width_;
    double height_;
    double lenght_;
    bool moving_ = false;
};

#endif /* !ARAYLIBOBJECT_HPP_ */
