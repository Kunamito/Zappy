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
public:
  Cam(Math::Vector3D pos, CameraProjection projection,
      Math::Vector3D target = 0);
  ~Cam();

  void update(void) {
    UpdateCamera(&cam, this->mode_);
    this->pos_ = Math::Vector3D(this->cam.position.x, this->cam.position.y,
                                this->cam.position.z);
  };
  void start3dMode(void) { BeginMode3D(this->cam); };
  void end3dMode(void) { EndMode3D(); };

  void setMode(CameraMode mode) { this->mode_ = mode; }
  void setPos(Math::Vector3D pos) { this->pos_ = pos; }
  void setTarget(Math::Vector3D target) { this->target_ = target; }
  void setCamera(Camera &camera) {this->cam = camera;}

  Camera getCamera(void) const {return this->cam;}
  CameraMode getMode(void) const { return mode_; }
  Math::Vector3D getPos(void) const { return this->pos_; }
  Math::Vector3D getTarget(void) const { return this->target_; }

private:
  Camera cam;
  Math::Vector3D pos_;
  Math::Vector3D target_;
  CameraProjection projection_;
  CameraMode mode_;
  float fov_ = 45.;
};

#endif /* !CAM_HPP_ */
