/*
** EPITECH PROJECT, 2025
** graphics
** File description:
** Window
*/

#ifndef WINDOW_HPP_
#define WINDOW_HPP_

#include <cstddef>
#include <raylib.h>
#include <string>

class Window {
public:
  Window(size_t width, size_t height, const std::string &title = "Titre",
         size_t framerate = 60);
  ~Window();

  bool shouldClose(void) { return !WindowShouldClose(); }
  void startDrawing(void) { BeginDrawing(); }
  void stopDrawing(void) { EndDrawing(); }
  void clear(Color color) { ClearBackground(color); }


protected:
  size_t width_;
  size_t height_;
  size_t framerate_;
  std::string title_;
};

#endif /* !WINDOW_HPP_ */
