/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** Core
*/

#include "graphical/Core.hpp"

#include <raylib.h>
#include <rlgl.h>

#include <cfloat>
#include <cstddef>
#include <cstdlib>
#include <filesystem>
#include <format>
#include <functional>
#include <memory>
#include <optional>
#include <string>

#include "Data/Egg.hpp"
#include "Data/Ressources.hpp"
#include "Events.hpp"
#include "GameInfo.hpp"
#include "graphical/Cam.hpp"
#include "graphical/IRayLibObject.hpp"
#include "graphical/RayLibCube.hpp"
#include "graphical/RayLibModel.hpp"
#include "graphical/Window.hpp"
#include "imgui.h"
#include "rlImGui.h"
#include "utils/Vector.hpp"

static void DrawTextCodepoint3D(Font font, int codepoint, Vector3 position,
                                float fontSize, bool backface, Color tint) {
    // Character index position in sprite font
    // NOTE: In case a codepoint is not available in the font, index returned
    // points to '?'
    int index = GetGlyphIndex(font, codepoint);
    float scale = fontSize / (float)font.baseSize;

    // Character destination rectangle on screen
    // NOTE: We consider charsPadding on drawing
    position.x +=
        (float)(font.glyphs[index].offsetX - font.glyphPadding) * scale;
    position.z +=
        (float)(font.glyphs[index].offsetY - font.glyphPadding) * scale;

    // Character source rectangle from font texture atlas
    // NOTE: We consider chars padding when drawing, it could be required for
    // outline/glow shader effects
    Rectangle srcRec = {font.recs[index].x - (float)font.glyphPadding,
                        font.recs[index].y - (float)font.glyphPadding,
                        font.recs[index].width + 2.0f * font.glyphPadding,
                        font.recs[index].height + 2.0f * font.glyphPadding};

    float width =
        (float)(font.recs[index].width + 2.0f * font.glyphPadding) * scale;
    float height =
        (float)(font.recs[index].height + 2.0f * font.glyphPadding) * scale;

    if (font.texture.id > 0) {
        const float x = 0.0f;
        const float y = 0.0f;
        const float z = 0.0f;

        // normalized texture coordinates of the glyph inside the font texture
        // (0.0f -> 1.0f)
        const float tx = srcRec.x / font.texture.width;
        const float ty = srcRec.y / font.texture.height;
        const float tw = (srcRec.x + srcRec.width) / font.texture.width;
        const float th = (srcRec.y + srcRec.height) / font.texture.height;

        rlCheckRenderBatchLimit(4 + 4 * backface);
        rlSetTexture(font.texture.id);

        rlPushMatrix();
        rlTranslatef(position.x, position.y, position.z);

        rlBegin(RL_QUADS);
        rlColor4ub(tint.r, tint.g, tint.b, tint.a);

        // Front Face
        rlNormal3f(0.0f, 1.0f, 0.0f);  // Normal Pointing Up
        rlTexCoord2f(tx, ty);
        rlVertex3f(x, y, z);  // Top Left Of The Texture and Quad
        rlTexCoord2f(tx, th);
        rlVertex3f(x, y, z + height);  // Bottom Left Of The Texture and Quad
        rlTexCoord2f(tw, th);
        rlVertex3f(x + width, y,
                   z + height);  // Bottom Right Of The Texture and Quad
        rlTexCoord2f(tw, ty);
        rlVertex3f(x + width, y, z);  // Top Right Of The Texture and Quad

        if (backface) {
            // Back Face
            rlNormal3f(0.0f, -1.0f, 0.0f);  // Normal Pointing Down
            rlTexCoord2f(tx, ty);
            rlVertex3f(x, y, z);  // Top Right Of The Texture and Quad
            rlTexCoord2f(tw, ty);
            rlVertex3f(x + width, y, z);  // Top Left Of The Texture and Quad
            rlTexCoord2f(tw, th);
            rlVertex3f(x + width, y,
                       z + height);  // Bottom Left Of The Texture and Quad
            rlTexCoord2f(tx, th);
            rlVertex3f(x, y,
                       z + height);  // Bottom Right Of The Texture and Quad
        }
        rlEnd();
        rlPopMatrix();

        rlSetTexture(0);
    }
}

static void DrawText3D(Font font, const char *text, Vector3 position,
                       float fontSize, float fontSpacing, float lineSpacing,
                       bool backface, Color tint) {
    int length = TextLength(text);  // Total length in bytes of the text,
                                    // scanned by codepoints in loop

    float textOffsetY = 0.0f;  // Offset between lines (on line break '\n')
    float textOffsetX = 0.0f;  // Offset X to next character to draw

    float scale = fontSize / (float)font.baseSize;

    for (int i = 0; i < length;) {
        // Get next codepoint from byte string and glyph index in font
        int codepointByteCount = 0;
        int codepoint = GetCodepoint(&text[i], &codepointByteCount);
        int index = GetGlyphIndex(font, codepoint);

        // NOTE: Normally we exit the decoding sequence as soon as a bad byte is
        // found (and return 0x3f) but we need to draw all of the bad bytes
        // using the '?' symbol moving one byte
        if (codepoint == 0x3f) codepointByteCount = 1;

        if (codepoint == '\n') {
            // NOTE: Fixed line spacing of 1.5 line-height
            // TODO: Support custom line spacing defined by user
            textOffsetY += fontSize + lineSpacing;
            textOffsetX = 0.0f;
        } else {
            if ((codepoint != ' ') && (codepoint != '\t')) {
                DrawTextCodepoint3D(
                    font, codepoint,
                    (Vector3){position.x + textOffsetX, position.y,
                              position.z + textOffsetY},
                    fontSize, backface, tint);
            }

            if (font.glyphs[index].advanceX == 0)
                textOffsetX +=
                    (float)font.recs[index].width * scale + fontSpacing;
            else
                textOffsetX +=
                    (float)font.glyphs[index].advanceX * scale + fontSpacing;
        }

        i += codepointByteCount;  // Move text bytes counter to next codepoint
    }
}

Core::Core(double width, double height, Math::Vector3D camPos, size_t framerate,
           GameInfo &infos)
    : window_(width, height, "", framerate),
      cam_(camPos, CAMERA_PERSPECTIVE, {0}),
      gameInfos_(infos) {
    infos.updateMapSize();
    infos.updateTimeUnit();
    infos.updateAllTiles();
    infos.updateTeamNames();
    models_.insert_or_assign("1", LoadModel("graphics/assets/3D/robot.glb"));
    for (const auto &[_, name] : Ressources::names) {
        this->models_.insert_or_assign(
            name, LoadModel(("graphics/assets/3D/" + name + ".glb").c_str()));
    }
    int temp = 0;
    ModelAnimation *anims =
        LoadModelAnimations("graphics/assets/3D/robot.glb", &temp);
    std::vector<ModelAnimation> modelAnims(anims, anims + temp);
    animations_.insert_or_assign("2", std::make_pair(modelAnims, temp));
    this->fonts_.insert_or_assign("1", GetFontDefault());
    std::filesystem::path assetsPath =
        std::filesystem::current_path() / "graphics/assets/textures";
    for (const auto &entry : std::filesystem::directory_iterator(assetsPath)) {
        if (entry.path().extension() == ".png") {
            std::string name = entry.path().stem().string();
            this->textures_.insert_or_assign(
                name, LoadTexture(entry.path().string().c_str()));
        }
    }
    rlImGuiSetup(true);
}

void Core::updateMapSize(void) {
    int mapX = this->gameInfos_.get().getMapX();
    int mapY = this->gameInfos_.get().getMapY();
    if (this->mapX_ == mapX && this->mapY_ == mapY) return;
    this->mapX_ = mapX;
    this->mapY_ = mapY;
    for (size_t i = 0; i < gameInfos_.get().getMapX(); i++) {
        for (size_t j = 0; j < gameInfos_.get().getMapY(); j++) {
            std::string name =
                "platform_" + std::to_string(i) + "_" + std::to_string(j);
            if (objects_.find(name) != objects_.end()) {
                objects_.at(name)->setPos(Math::Vector3D(
                    i * TILE_MULTIPLICATOR, 0.0f, j * TILE_MULTIPLICATOR));
                continue;
            }
            double height = ((GetImageColor(this->img_, i, j).r - (255. / 2)) /
                             (255. / 2)) *
                            TILE_MULTIPLICATOR * 2;
            std::string texture =
                (GetImageColor(this->img_, i, j).r < 80    ? "sand"
                 : GetImageColor(this->img_, i, j).r > 180 ? "stone"
                                                           : "grass");
            objects_.insert_or_assign(
                name,
                std::make_unique<RayLibCube>(
                    Math::Vector3D(i * TILE_MULTIPLICATOR, height,
                                   j * TILE_MULTIPLICATOR),
                    TILE_MULTIPLICATOR, std::ref(this->textures_.at(texture))));
        }
    }
}

void Core::updateRessources(void) {
    const std::vector<std::vector<Tile>> tiles =
        this->gameInfos_.get().getTilesLoc();

    for (const auto &[key, value] : this->objects_) {
        if (key.find("ressource_") == std::string::npos) {
            continue;
        }
        Math::Vector3D rota = (Math::Vector3D){0, DEG2RAD * 1, 0};
        if (key.find("linemate") != std::string::npos ||
            key.find("phiras") != std::string::npos) {
            rota = (Math::Vector3D){0, 0, DEG2RAD * 1};
        }
        // if () {
        //     rota = (Math::Vector3D){DEG2RAD * 1, 0, 0};
        // }
        value->setRotation(value->getRotation() + rota);
    }
}

void Core::movePlayer(const std::string &key) {
    objects_.at(key)->setMoving(false);
    std::optional<Player> player = gameInfos_.get().getPlayer(key);
    if (!player.has_value()) return;
    Math::Vector3D nextPos(
        player.value().getPosX() * TILE_MULTIPLICATOR,
        objects_.at("platform_" +
                    std::to_string((int)player.value().getPosX()) + "_" +
                    std::to_string((int)player.value().getPosY()))
                ->getPos()
                .y +
            TILE_MULTIPLICATOR / 2.,
        player.value().getPosY() * TILE_MULTIPLICATOR);
    Math::Vector3D offset = nextPos - objects_.at(key)->getPos();
    if (offset.length() < 0.06) return;
    objects_.at(key)->setMoving(true);
    Math::Vector3D speed = offset / 70;
    objects_.at(key)->setPos(objects_.at(key)->getPos() + speed);
}

void Core::updatePlayers(void) {
    std::optional<std::map<std::string, Player>> players =
        this->gameInfos_.get().getPlayers();
    if (!players.has_value()) return;
    for (auto const &[key, player] : players.value()) {
        if (objects_.find(key) == objects_.end()) break;
        gameInfos_.get().updatePlayerPos(key);
    }
    for (auto const &[key, player] : players.value()) {
        if (objects_.find(key) == objects_.end()) break;
        movePlayer(key);
    }
}

void Core::rotatePlayer(const std::string &key) {
    std::optional<Player> player = gameInfos_.get().getPlayer(key);
    if (!player.has_value()) return;
    Math::Vector3D rotation = objects_.at(key)->getRotation();
    if (player.value().getOrientation() == Orientation::North)
        rotation.y = DEG2RAD * 180;
    else if (player.value().getOrientation() == Orientation::South)
        rotation.y = 0;
    else if (player.value().getOrientation() == Orientation::East)
        rotation.y = DEG2RAD * 270;
    else if (player.value().getOrientation() == Orientation::West)
        rotation.y = DEG2RAD * 90;
    objects_.at(key)->setRotation(rotation);
}

void Core::updateObjects(void) {
    if (!objects_.size()) return;
    for (auto const &[key, object] : objects_) {
        if ((this->cam_.getPos() - object->getPos()).length() >
            this->renderDistance_)
            continue;
        object->draw();
        object->update();
    }
}

void Core::disableCrossair(void) {
    if (IsKeyPressed(KEY_K)) {
        if (window_.isCrossair_()) {
            this->window_.setCrossair_(false);
            DisableCursor();
        } else {
            this->window_.setCrossair_(true);
            EnableCursor();
        }
    }
}

void Core::tacticMode(void) {
    if (this->cam_.getMoving()) {
        this->cam_.setMoving(false);
    }
    this->cam_.setMoving(true);
    this->cam_.setDestinationPos(Math::Vector3D(
        this->mapX_, this->mapX_ * this->mapY_ / 4., this->mapY_));
    this->cam_.setDestinationTarget(
        Math::Vector3D(this->mapX_, 0, this->mapY_));
}

void Core::handleKeyboard(void) {
    for (const auto &[key, function] : keyboardFunctions_) {
        if (IsKeyPressed(key)) {
            function();
        }
    }
}

void Core::handleMouse(void) {
    if (!this->window_.isCrossair_() ||
        !IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        return;

    ImGuiIO &io = ImGui::GetIO();
    if (io.WantCaptureMouse) {
        return;
    }
    Ray pickingRay = {0};
    RayCollision collision = {0};
    collision.distance = FLT_MAX;
    std::string hitObjectName("");

    for (const auto &[key, object] : objects_) {
        object->setColor(WHITE);
        pickingRay = GetMouseRay(GetMousePosition(), cam_.getCamera());
        RayCollision temp = GetRayCollisionBox(
            pickingRay, {Vector3(object->getPos().x - object->getScale().x,
                                 object->getPos().y - object->getScale().y,
                                 object->getPos().z - object->getScale().z),
                         Vector3(object->getPos().x + object->getScale().x,
                                 object->getPos().y + object->getScale().y,
                                 object->getPos().z + object->getScale().z)});
        if (temp.hit && temp.distance < collision.distance) {
            hitObjectName = key;
            collision = temp;
        }
    }
    if (hitObjectName.empty()) {
        return;
    }
    objects_.at(hitObjectName)->setColor(LIGHTGRAY);
    if (hitObjectName.find("platform_") != std::string::npos) {
        selectedTile_.second =
            objects_.at(hitObjectName)->getPos().x / TILE_MULTIPLICATOR;
        selectedTile_.first =
            objects_.at(hitObjectName)->getPos().z / TILE_MULTIPLICATOR;
        return;
    }
    std::map<std::string, Player> players = gameInfos_.get().getPlayersLoc();
    if (players.find(hitObjectName) != players.end()) {
        selectedPlayer_ = hitObjectName;
        return;
    }
    std::map<std::string, Egg> eggs = gameInfos_.get().getEggsLoc();
    if (eggs.find(hitObjectName) != eggs.end()) {
        selectedEgg_ = hitObjectName;
        return;
    }
}

void Core::handleEvents(void) {
    Events events;

    while (gameInfos_.get()._events.getEvents(events)) {
        if (events.type == Events::PLAYER) {
            if (events.desc == Events::DESTUCTION) {
                objects_.erase(events.id);
            }
            if (events.desc == Events::CREATION) {
                objects_.insert_or_assign(
                    events.id,
                    std::make_unique<RayLibModel>(
                        Math::Vector3D(
                            events.tileX * TILE_MULTIPLICATOR,
                            objects_.at("platform_" +
                                        std::to_string(events.tileX) + "_" +
                                        std::to_string(events.tileY))
                                    ->getPos()
                                    .y +
                                TILE_MULTIPLICATOR / 2.,
                            events.tileY * TILE_MULTIPLICATOR),
                        std::ref(models_.at("1")),
                        std::ref(animations_.at("2").first), 10, 0,
                        Math::Vector3D(TILE_MULTIPLICATOR / 10.)));
            }
            if (events.desc == Events::ROTATION) {
                rotatePlayer(events.id);
            }
            if (events.customEvent == Events::TAKE_RESSOURCE) {
                std::string objectId =
                    std::format("ressource_{}_{}_{}",
                                Ressources::names.at(events.ressource),
                                events.tileX, events.tileY);
                if (this->gameInfos_.get()
                            .getTilesLoc()[events.tileY][events.tileX]
                            .getRessources()[events.ressource] == 0 &&
                    this->objects_.find(objectId) != this->objects_.end()) {
                    this->objects_.erase(objectId);
                }
            }
            if (events.customEvent == Events::DROP_RESSOURCE) {
                std::cout << "drop" << std::endl;
                std::string objectId =
                    std::format("ressource_{}_{}_{}",
                                Ressources::names.at(events.ressource),
                                events.tileX, events.tileY);
                if (this->objects_.find(objectId) == this->objects_.end()) {
                    objects_.insert_or_assign(
                        objectId,
                        std::make_unique<RayLibModel>(
                            Math::Vector3D(
                                (events.tileX +
                                 Ressources::offset.at(events.ressource).x) *
                                    TILE_MULTIPLICATOR,
                                (objects_
                                     .at("platform_" +
                                         std::to_string(events.tileX) + "_" +
                                         std::to_string(events.tileY))
                                     ->getPos()
                                     .y +
                                 TILE_MULTIPLICATOR / 2.) +
                                    1,
                                (events.tileY +
                                 Ressources::offset.at(events.ressource).x) *
                                    TILE_MULTIPLICATOR),
                            std::ref(models_.at(
                                Ressources::names.at(events.ressource))),
                            std::nullopt, 10,
                            (Math::Vector3D){
                                events.ressource == Ressources::linemate ||
                                        events.ressource == Ressources::phiras
                                    ? (DEG2RAD * -90)
                                    : 0,
                                0, 0},
                            Math::Vector3D(
                                TILE_MULTIPLICATOR /
                                (30. + (events.ressource <= Ressources::linemate
                                            ? 120.
                                            : 0.)))));
                }
            }
        }
    }
}

void Core::run(std::atomic<bool> &running) {
    this->updateMapSize();
    this->cam_.setMode(CAMERA_FREE);

    while (this->window_.shouldClose() && running) {
        if (this->window_.windowFocused() && !this->window_.isCrossair_())
            this->cam_.update();
        SetWindowTitle(std::to_string(GetFPS()).c_str());
        this->window_.startDrawing();
        this->window_.clear(WHITE);
        this->cam_.start3dMode();
        this->window_.drawGrid(40, 2.0f);
        this->updatePlayers();
        this->updateRessources();
        this->updateObjects();
        this->cam_.end3dMode();
        this->updateUI();
        this->window_.stopDrawing();
        this->handleKeyboard();
        this->handleMouse();
        this->handleEvents();
    }
}

Core::~Core() {
    rlImGuiShutdown();
}
