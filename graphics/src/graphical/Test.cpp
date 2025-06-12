/*
** EPITECH PROJECT, 2025
** graphics
** File description:
** Test
*/

#include "graphical/Cam.hpp"
#include "graphical/Entity.hpp"
#include "graphical/RayLibObject.hpp"
#include "graphical/Window.hpp"
#include "utils/Vector.hpp"
#include <cerrno>
#include <cstddef>
#include <cstdlib>
#include <ctime>
#include <map>
#include <raylib.h>
#include <unistd.h>
#include <utility>

#define WIDTH 800
#define HEIGHT 600

int main(int ac, char **av) {
  std::srand(std::time(NULL));
  SetTraceLogLevel(0);
  Window window(WIDTH, HEIGHT, "MyWindow");
  Cam cam({6}, CAMERA_PERSPECTIVE, {0});
  std::map<std::string, Model> models;
  std::map<std::string, std::pair<ModelAnimation *, int>> animations;
  std::vector<RayLibObject> objects;
  int test = 0;

  models.insert_or_assign(av[1], LoadModel(av[1]));
  int temp = 0;
  ModelAnimation *anim = LoadModelAnimations(av[2], &temp);
  animations.insert_or_assign(av[2], std::make_pair(anim, temp));
  for (float i = 0; i < 5; ++i) {
    for (float j = 0; j < 5; ++j) {
      objects.emplace_back(Entity::CHARACTER, Math::Vector3D(0), av[1], av[2]);
      objects.back().setPos({i * 5, 0, j * 5});
    }
  }

  while (window.shouldClose()) {
    cam.setMode(CAMERA_FREE);
    cam.update();
    window.startDrawing();
    window.clear(WHITE);
    cam.start3dMode();
    DrawGrid(40, 2.0f);
    if (IsKeyPressed(KEY_U)) {
      for (auto &obj : objects) {
        obj.setCurrentAnim(std::rand() % temp);
      }
    }
    for (auto &obj : objects) {
      obj.setFrameCount(animations.at(obj.getAnimations())
                            .first[obj.getCurrentAnim()]
                            .frameCount);
      obj.update();
      UpdateModelAnimation(
          models.at(obj.getModel()),
          animations.at(obj.getAnimations()).first[obj.getCurrentAnim()],
          obj.getCurrentFrame());
      DrawModel(models.at(obj.getModel()),
                Vector3(obj.getPos().x, obj.getPos().y, obj.getPos().z),
                obj.getScale().x, WHITE);
    }
    cam.end3dMode();
    window.stopDrawing();
  }
  return 0;
}