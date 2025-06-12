/*
** EPITECH PROJECT, 2025
** graphics
** File description:
** RayLibObject
*/

#ifndef RAYLIBOBJECT_HPP_
#define RAYLIBOBJECT_HPP_

#include "Entity.hpp"
#include "utils/Vector.hpp"
#include <cstddef>
#include <raylib.h>

class RayLibObject : public Entity {
public:
  RayLibObject(enum entityType type, Math::Vector3D pos,
               Math::Vector3D rotation = 0, Math::Vector3D scale = 1);
  RayLibObject(enum entityType type, Math::Vector3D pos, const std::string &modelPath, const std::string &animPath,
               Math::Vector3D rotation = 0, Math::Vector3D scale = 1);
  RayLibObject(const RayLibObject &other);
  ~RayLibObject();

  void setModel(const std::string &model) {this->model_ = model;}
  void setAnimations(const std::string &animations) {this->animations_ = animations;}
  void setNbAnims(int nb) {this->nbAnims_ = nb;}
  void setFrameCount(size_t frameCount) {this->frameCount_ = frameCount;}
  void setCurrentAnim(size_t currentAnim) {this->currentAnim_ = currentAnim;}
  void setCurrentFrame(size_t currentFrame) {this->currentFrame_ = currentFrame;}

  const std::string &getModel(void) {return this->model_;}
  const std::string &getAnimations(void) {return this->animations_;}
  size_t getFrameCount(void) {return this->frameCount_;}
  size_t getCurrentAnim(void) {return this->currentAnim_;}
  size_t getCurrentFrame(void) {return this->currentFrame_;}


  void update(void);

protected:
  std::string model_;
  std::string animations_;
  int nbAnims_;
  size_t frameCount_;
  size_t currentAnim_ = 0;
  size_t currentFrame_ = 0;
  bool copied = false;
};

#endif /* !RAYLIBOBJECT_HPP_ */
