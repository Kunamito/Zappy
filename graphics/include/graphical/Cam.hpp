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
  
  enum CamType {
    Cam3D,
    Cam2D,
  };

  Cam(Math::Vector3D pos, CameraProjection projection,
      Math::Vector3D target = 0);
  ~Cam();

  void update(void);
  void startMode(void) { if (this->type_ == Cam3D ) BeginMode3D(this->cam3D); };
  void endMode(void) { EndMode3D();};

  void setMode(CameraMode mode) { this->mode_ = mode; }
  void setPos(Math::Vector3D pos) { this->pos_ = pos; }
  void setTarget(Math::Vector3D target) { this->target_ = target; }
  void setCamera(Camera &camera) {this->cam3D = camera;}
  void setDestinationPos(Math::Vector3D pos) { this->destinationPos_ = pos; }
  void setDestinationTarget(Math::Vector3D target) { this->destinationTarget_ = target; }
  void setMoving(bool moving) {this->moving_ = moving;}
  void setType(enum CamType type) {this->type_ = type;}
  void gotoItem(Math::Vector3D pos);
  void setCamSpeed(int speed) { this->camSpeed = speed; }

  Camera getCamera(void) const {return this->cam3D;}
  void updatePos(void);
  CameraMode getMode(void) const { return mode_; }
  Math::Vector3D getPos(void) const { return this->pos_; }
  Math::Vector3D getTarget(void) const { return this->target_; }
  Math::Vector3D getDestinationPos(void) const { return this->destinationPos_; }
  Math::Vector3D getDestinationTarget(void) const { return this->destinationTarget_; }
  bool getMoving(void) const {return this->moving_;}
  enum CamType getType(void) const {return this->type_;}
  int getCamSpeed(void) const { return this->camSpeed; }
  

  private:
 enum CamType type_ = Cam3D;
 Camera3D cam3D;
 Camera2D cam2D = {0};
 Math::Vector3D pos_;
 Math::Vector3D destinationPos_;
 Math::Vector3D target_;
 Math::Vector3D destinationTarget_;
 CameraProjection projection_;
 CameraMode mode_;
 float fov_ = 45.;
 bool moving_ = false;
 int camSpeed = CAM_SPEED;
};

#endif /* !CAM_HPP_ */
