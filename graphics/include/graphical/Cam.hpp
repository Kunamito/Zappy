/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Cam
*/

#ifndef CAM_HPP_
#define CAM_HPP_

#include "utils/Vector.hpp"
#include <raylib.h>

class Cam {
  #define CAM_SPEED 1

public:
  Cam(Math::Vector3D pos, CameraProjection projection,
      Math::Vector3D target = 0);
  ~Cam();

  void update(void);
  void start3dMode(void) { BeginMode3D(this->cam); };
  void end3dMode(void) { EndMode3D(); };

  void setMode(CameraMode mode) { this->mode_ = mode; }
  void setPos(Math::Vector3D pos) { this->pos_ = pos; }
  void setTarget(Math::Vector3D target) { this->target_ = target; }
  void setCamera(Camera &camera) {this->cam = camera;}
  void setDestinationPos(Math::Vector3D pos) { this->destinationPos_ = pos; }
  void setDestinationTarget(Math::Vector3D target) { this->destinationTarget_ = target; }
  void setMoving(bool moving) {this->moving_ = moving;}

  Camera getCamera(void) const {return this->cam;}
  CameraMode getMode(void) const { return mode_; }
  Math::Vector3D getPos(void) const { return this->pos_; }
  Math::Vector3D getTarget(void) const { return this->target_; }
  Math::Vector3D getDestinationPos(void) const { return this->destinationPos_; }
  Math::Vector3D getDestinationTarget(void) const { return this->destinationTarget_; }
  bool getMoving(void) {return this->moving_;}

private:
  Camera cam;
  Math::Vector3D pos_;
  Math::Vector3D destinationPos_;
  Math::Vector3D target_;
  Math::Vector3D destinationTarget_;
  CameraProjection projection_;
  CameraMode mode_;
  float fov_ = 45.;
  bool moving_ = false;
};

#endif /* !CAM_HPP_ */
