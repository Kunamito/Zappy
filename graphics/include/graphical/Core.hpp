/*
** EPITECH PROJECT, 2025
** graphics
** File description:
** Core
*/

#ifndef CORE_HPP_
#define CORE_HPP_

#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <raylib.h>
#include <vector>

#include "GameInfo.hpp"
#include "graphical/Cam.hpp"
#include "graphical/IRayLibObject.hpp"
#include "graphical/Window.hpp"
#include "utils/Vector.hpp"

class Core {
public:
  Core(double width, double height, Math::Vector3D camPos, size_t framerate,
       GameInfo &infos);
  ~Core();

  void setGameInfos(GameInfo &infos) { gameInfos_ = infos; }
  void run(std::atomic<bool> &running);

private:
  void updateMapSize(void);
  void movePlayer(const std::string &key);
  void rotatePlayer(const std::string &key);
  void updatePlayers(void);
  void updateObjects(void);

  int mapX_;
  int mapY_;
  std::reference_wrapper<GameInfo> gameInfos_;
  Window window_;
  Cam cam_;
  std::map<std::string, Model> models_;
  std::map<std::string, std::pair<std::vector<ModelAnimation>, int>>
      animations_;
  std::map<std::string, Font> fonts_;
  std::map<std::string, std::unique_ptr<IRayLibObject>> objects_;
};

#endif /* !CORE_HPP_ */
