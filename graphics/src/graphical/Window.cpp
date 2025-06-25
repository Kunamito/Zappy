/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Window
*/

#include "graphical/Window.hpp"
#include "raylib.h"

Window::Window(size_t width, size_t height, const std::string &title,
               size_t framerate)
    : width_(width), height_(height), title_(title), framerate_(framerate) {
      SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(width, height, title.c_str());
  SetTargetFPS(framerate);
  DisableCursor();
  this->crossair_ = false;
}

Window::~Window() { CloseWindow(); }
