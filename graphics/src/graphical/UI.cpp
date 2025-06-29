/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** UI
*/

#include <cmath>
#include <format>
#include <optional>
#include <string>

#include "Data/Egg.hpp"
#include "Data/Player.hpp"
#include "Data/Ressources.hpp"
#include "GameInfo.hpp"
#include "graphical/Core.hpp"
#include "imgui.h"
#include "raylib.h"
#include "rlImGui.h"

static void DisplayRessources(Ressources const &ressources) {
    ImGui::Text("Food: %i", ressources.getRessourceAmmount(Ressources::food));
    ImGui::Text("Linemate: %i",
                ressources.getRessourceAmmount(Ressources::linemate));
    ImGui::Text("Deraumere: %i",
                ressources.getRessourceAmmount(Ressources::deraumere));
    ImGui::Text("Sibur: %i", ressources.getRessourceAmmount(Ressources::sibur));
    ImGui::Text("Mendiane: %i",
                ressources.getRessourceAmmount(Ressources::mendiane));
    ImGui::Text("Phiras: %i",
                ressources.getRessourceAmmount(Ressources::phiras));
    ImGui::Text("Thystame: %i",
                ressources.getRessourceAmmount(Ressources::thystame));
}

static void decodeBroadCasts(std::string &msg) {
    char ch = 0;
    int key = 10;
    for (int i = 0; msg[i] != '\0'; ++i) {
        ch = msg[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = ch - key;
            if (ch < 'a') {
                ch = ch + 'z' - 'a' + 1;
            }
            msg[i] = ch;
        } else if (ch >= 'A' && ch <= 'Z') {
            ch = ch - key;
            if (ch < 'A') {
                ch = ch + 'Z' - 'A' + 1;
            }
            msg[i] = ch;
        }
    }
}

void Core::updateUI(void) {
    std::optional<std::vector<std::vector<Tile>>> tiles =
        gameInfos_.get().getTiles();

    if (!this->window_.isCrossair_()) return;
    if (!tiles.has_value()) return;

    if (selectedEgg_ != "" && !gameInfos_.get().eggExists(selectedEgg_)) {
        selectedEgg_ = "";
    }
    if (selectedPlayer_ != "" &&
        !gameInfos_.get().playerExists(selectedPlayer_)) {
        selectedPlayer_ = "";
    }

    rlImGuiBegin();

    bool is_tile = true;
    if (selectedTile_.first != -1 && selectedTile_.second != -1) {
        ImGui::Begin("Tile Info", &is_tile);
        ImGui::Text("Selected: Y: %i X: %i", this->selectedTile_.first,
                    this->selectedTile_.second);
        DisplayRessources(tiles.value()
                              .at(selectedTile_.first)
                              .at(selectedTile_.second)
                              .getRessources());
        ImGui::End();
    }
    if (!is_tile) {
        selectedTile_.first = -1;
        selectedTile_.second = -1;
    }

    ImGui::Begin("Window Options");
    ImGui::SliderInt("Render Distance", &this->renderDistance_, 10, 300);
    int camSpeed = this->cam_.getCamSpeed();
    ImGui::SliderInt("Cam speed", &camSpeed, 1, 100);
    this->cam_.setCamSpeed(camSpeed);
    ImGui::End();

    ImGui::Begin("Game Info");
    ImGui::Text("Teams:");
    for (auto const &[name, _] : gameInfos_.get().getTeamsLoc()) {
        if (ImGui::Button(name.c_str())) {
            selectedTeam_ = name;
        }
    }
    ImGui::Text("Levels:");
    for (const auto &[key, player] : gameInfos_.get().getPlayersLoc()) {
        ImGui::Text("%d", player.getLevel());
        ImGui::SameLine();
    }
    ImGui::NewLine();
    ImGui::Text("Broadcasts:");
    for (auto const &i : gameInfos_.get().getBroadcastsLoc()) {
        ImGui::Text("%s", i.c_str());
    }

    ImGui::Text("Server Messages:");
    for (auto const &i : gameInfos_.get().getServerMessages()) {
        ImGui::Text("%s", i.c_str());
    }
    float speed = gameInfos_.get().getSpeed();
    ImGui::SliderFloat("Game Speed", &speed, 1, 300);
    if (speed != gameInfos_.get().getSpeed()) {
        gameInfos_.get().setTimeUnit(std::round(speed));
        gameInfos_.get().updateTimeUnit();
    }
    ImGui::End();


    bool is_player = true;
    if (selectedPlayer_ != "") {
        std::optional<Player> pOpt =
            gameInfos_.get().getPlayer(selectedPlayer_);
        if (pOpt.has_value()) {
            Player p = pOpt.value();
            objects3D_.at(p.getId())->setColor(LIGHTGRAY);
            ImGui::Begin("Player Info", &is_player);
            ImGui::Text("Id: %s", p.getId().c_str());
            ImGui::Text("Level: %d", p.getLevel());
            ImGui::Text("Team: %s", p.getTeamName().c_str());
            ImGui::Text("X: %d", p.getPosX());
            ImGui::Text("Y: %d", p.getPosY());
            ImGui::Text("Orientation: %s", p.getOrientationStr().c_str());
            if (p.isEncanting()) {
                ImGui::Text("Is encanting !");
            }
            DisplayRessources(p.getInventory());
            if (ImGui::Button("Goto Player")) {
                cam_.gotoItem(objects3D_
                                  .at("platform_" +
                                      std::to_string((int)p.getPosY()) + "_" +
                                      std::to_string((int)p.getPosX()))
                                  ->getPos());
            }

            ImGui::End();
        }
    }
    if (!is_player) {
        objects3D_.at(selectedPlayer_)
            ->setColor(objects3D_.at(selectedPlayer_)->getBaseColor());
        selectedPlayer_ = "";
    }

    bool is_team = true;
    if (selectedTeam_ != "") {
        ImGui::Begin("Team Info", &is_team);
        TeamInfo t = gameInfos_.get().getTeamInfos(selectedTeam_);
        ImGui::Text("Team: %s", t.TeamName.c_str());
        ImGui::Text("Players: %lu", t.Players.size());
        for (auto const &i : t.Players) {
            if (ImGui::Button(i.getId().c_str())) {
                selectedPlayer_ = i.getId();
            }
        }
        ImGui::Text("Eggs: %lu", t.Eggs.size());
        for (auto const &i : t.Eggs) {
            if (ImGui::Button(i.id.c_str())) {
                selectedEgg_ = i.id;
            }
        }
        ImGui::End();
    }
    if (!is_team) {
        selectedTeam_ = "";
    }

    bool is_egg = true;
    if (selectedEgg_ != "") {
        ImGui::Begin("Egg Info", &is_egg);
        Egg t = gameInfos_.get().getEgg(selectedEgg_);
        objects3D_.at(std::format("egg_{}_{}", t._Ypos, t._Xpos))
            ->setColor(LIGHTGRAY);
        ImGui::Text("Team: %s", t.TeamName.c_str());
        ImGui::Text("X: %d", t._Xpos);
        ImGui::Text("Y: %d", t._Ypos);
        if (ImGui::Button("Goto egg")) {
            cam_.gotoItem(objects3D_
                              .at("platform_" + std::to_string((int)t._Ypos) +
                                  "_" + std::to_string((int)t._Xpos))
                              ->getPos());
        }
        ImGui::End();
    }
    if (!is_egg) {
        Egg t = gameInfos_.get().getEgg(selectedEgg_);
        objects3D_.at(std::format("egg_{}_{}", t._Ypos, t._Xpos))
            ->setColor(
                objects3D_.at(std::format("egg_{}_{}", t._Ypos, t._Xpos))
                    ->getBaseColor());
        selectedEgg_ = "";
    }
    rlImGuiEnd();
}
