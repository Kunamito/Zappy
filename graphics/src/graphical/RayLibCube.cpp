/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** RayLibCube
*/

#include "graphical/RayLibCube.hpp"

void DrawCubeTexture(Texture2D texture, Vector3 position, float width,
                     float height, float length, Color color) {
    float x = position.x;
    float y = position.y;
    float z = position.z;

    rlSetTexture(texture.id);


    rlBegin(RL_QUADS);
    rlColor4ub(color.r, color.g, color.b, color.a);

    rlNormal3f(0.0f, 0.0f, 1.0f);
    rlTexCoord2f(1./3, 2./4);
    rlVertex3f(x - width / 2, y - height / 2, z + length / 2);
    rlTexCoord2f(2./3, 2./4);
    rlVertex3f(x + width / 2, y - height / 2, z + length / 2);
    rlTexCoord2f(2./3, 1./4);
    rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
    rlTexCoord2f(1./3, 1./4);
    rlVertex3f(x - width / 2, y + height / 2, z + length / 2);

    rlNormal3f(0.0f, 0.0f, -1.0f);
    rlTexCoord2f(2./3, 3./4);
    rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
    rlTexCoord2f(2./3, 4./4);
    rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
    rlTexCoord2f(1./3, 4./4);
    rlVertex3f(x + width / 2, y + height / 2, z - length / 2);
    rlTexCoord2f(1./3, 3./4);
    rlVertex3f(x + width / 2, y - height / 2, z - length / 2);

    rlNormal3f(0.0f, 1.0f, 0.0f);
    rlTexCoord2f(1./3, 1./4);
    rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
    rlTexCoord2f(1./3, 0./4);
    rlVertex3f(x - width / 2, y + height / 2, z + length / 2);
    rlTexCoord2f(2./3, 0./4);
    rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
    rlTexCoord2f(2./3, 1./4);
    rlVertex3f(x + width / 2, y + height / 2, z - length / 2);

    rlNormal3f(0.0f, -1.0f, 0.0f);
    rlTexCoord2f(2./3, 3./4);
    rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
    rlTexCoord2f(1./3, 3./4);
    rlVertex3f(x + width / 2, y - height / 2, z - length / 2);
    rlTexCoord2f(1./3, 2./4);
    rlVertex3f(x + width / 2, y - height / 2, z + length / 2);
    rlTexCoord2f(2./3, 2./4);
    rlVertex3f(x - width / 2, y - height / 2, z + length / 2);

    rlNormal3f(1.0f, 0.0f, 0.0f);
    rlTexCoord2f(2./3, 2./4);
    rlVertex3f(x + width / 2, y - height / 2, z - length / 2);
    rlTexCoord2f(3./3, 2./4);
    rlVertex3f(x + width / 2, y + height / 2, z - length / 2);
    rlTexCoord2f(3./3, 3./4);
    rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
    rlTexCoord2f(2./3, 3./4);
    rlVertex3f(x + width / 2, y - height / 2, z + length / 2);

    rlNormal3f(-1.0f, 0.0f, 0.0f);
    rlTexCoord2f(1./3, 2./4);
    rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
    rlTexCoord2f(1./3, 3./4);
    rlVertex3f(x - width / 2, y - height / 2, z + length / 2);
    rlTexCoord2f(0./3, 3./4);
    rlVertex3f(x - width / 2, y + height / 2, z + length / 2);
    rlTexCoord2f(0./3, 2./4);
    rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
    rlEnd();

    rlSetTexture(0);
}

void RayLibCube::draw(void) {
    if (this->texture_.has_value()) {
        DrawCubeTexture(this->texture_.value().get(), Vector3(this->pos_.x, this->pos_.y, this->pos_.z),
                        this->width_, this->height_, this->lenght_, this->color_);
    } else {
        DrawCube(Vector3(this->pos_.x, this->pos_.y, this->pos_.z), this->width_, this->height_, this->lenght_,
                 this->color_);
    }
};