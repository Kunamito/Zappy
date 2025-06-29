/*
** EPITECH PROJECT, 2025
** graphics
** File description:
** Window
*/

#ifndef WINDOW_HPP_
#define WINDOW_HPP_

#include <raylib.h>

#include <cstddef>
#include <string>

class Window {
   public:
    Window(size_t width, size_t height, const std::string &title = "Titre",
           size_t framerate = 60);
    ~Window();

    bool shouldClose(void) {
        return !WindowShouldClose();
    }
    bool windowFocused(void) {
        return IsWindowFocused();
    }
    bool isCrossair_() {
        return this->crossair_;
    }

    void startDrawing(void) {
        BeginDrawing();
    }
    void stopDrawing(void) {
        EndDrawing();
    }
    void clear(Color color) {
        ClearBackground(color);
    }
    void drawGrid(int slices, float spacing) {
        DrawGrid(slices, spacing);
    }
    void setCrossair_(bool crossair_) {
        this->crossair_ = crossair_;
    }

   private:
    size_t width_;
    size_t height_;
    size_t framerate_;
    std::string title_;
    bool crossair_;
};

#endif /* !WINDOW_HPP_ */
