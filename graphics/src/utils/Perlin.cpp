/*
** EPITECH PROJECT, 2025
** B-OOP-400-PAR-4-1-raytracer-boris.cheng
** File description:
** Vector
*/

#include "utils/Perlin.hpp"

#include <cmath>
#include <cstdlib>

PerlinNoise::PerlinNoise(std::size_t nbVectorX, std::size_t nbVectorY,
                         std::size_t realSizeX, std::size_t realSizeY) noexcept
    : x_(nbVectorX),
      y_(nbVectorY),
      realX_(realSizeX),
      realY_(realSizeY),
      map_((this->x_ + 1) * (this->y_ + 1), {0, 0, 0}) {
    for (auto &it : this->map_) {
        it.x = rand();
        it.y = rand();
        it.normalize();
    }
}

const Math::Vector3D &PerlinNoise::getVectorAt(size_t x,
                                               size_t y) const noexcept {
    size_t index = (size_t)((y * ((double)this->x_ + 1)) + x); 
    return this->map_[index];
}

double PerlinNoise::noiseAt(double x, double y) const {
    const Math::Vector3D &upLeft = this->getVectorAt(x, y);
    const Math::Vector3D &downLeft = this->getVectorAt(x, y + 1);
    const Math::Vector3D &upRight = this->getVectorAt(x + 1, y);
    const Math::Vector3D &downRight = this->getVectorAt(x + 1, y + 1);

    double xPercent = x - (int)x;
    double yPercent = y - (int)y;

    double dLValue = xPercent * cos(downLeft.degreeAngle2D()) +
                     (1 - yPercent) * sin(downLeft.degreeAngle2D());
    double uLValue = xPercent * cos(upLeft.degreeAngle2D()) +
                     yPercent * sin(upLeft.degreeAngle2D());
    double dRValue = (1 - xPercent) * cos(downRight.degreeAngle2D()) +
                     (1 - yPercent) * sin(downRight.degreeAngle2D());
    double uRValue = (1 - xPercent) * cos(upRight.degreeAngle2D()) +
                     yPercent * sin(upRight.degreeAngle2D());

    double up = (1 - xPercent) * uRValue + xPercent * uLValue;
    double down = (1 - xPercent) * dRValue + xPercent * dLValue;

    return (1 - yPercent) * up + yPercent * down;
}

double PerlinNoise::noiseAtCoordinates(std::size_t x,
                                       std::size_t y) const noexcept {
    double realX = ((double)x * (double)this->x_) / (double)this->realX_;
    double realY = ((double)y * (double)this->y_) / (double)this->realY_;

    return this->noiseAt(realX, realY);
}