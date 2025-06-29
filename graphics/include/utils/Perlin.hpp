/*
** EPITECH PROJECT, 2025
** graphics
** File description:
** Window
*/

#pragma once

#include <cstddef>
#include <vector>
#include "Vector.hpp"

class PerlinNoise {
   public:
    PerlinNoise(std::size_t nbVectorX, std::size_t nbVectorY,
                std::size_t realSizeX, std::size_t realSizeY) noexcept;
    double noiseAt(double x, double y) const;
    double noiseAtCoordinates(std::size_t x, std::size_t y) const noexcept;

   private:
    const Math::Vector3D &getVectorAt(size_t x, size_t y) const noexcept;
    const std::size_t x_;
    const std::size_t y_;
    const std::size_t realX_;
    const std::size_t realY_;
    std::vector<Math::Vector3D> map_;
};