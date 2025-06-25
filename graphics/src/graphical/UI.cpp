/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** UI
*/

#include <stdexcept>

#include "graphical/Core.hpp"
#include "imgui.h"
#include "rlImGui.h"

void Core::updateUI(void) {
    std::optional<std::vector<std::vector<Tile>>> tiles =
        gameInfos_.get().getTiles();

    if (!this->window_.isCrossair_()) return;
    if (!tiles.has_value()) return;

    rlImGuiBegin();
    ImGuiIO &io = ImGui::GetIO();

    if ((selectedTile_.first > 0 && selectedTile_.first < mapY_) &&
        (selectedTile_.second > 0 && selectedTile_.second < mapX_)) {
        Ressources ressources = tiles.value()
                                    .at(selectedTile_.first)
                                    .at(selectedTile_.second)
                                    .getRessources();

        ImGui::Begin("Tile Info");
        ImGui::Text("Selected: %i %i", this->selectedTile_.first,
                    this->selectedTile_.second);
        ImGui::Text("Food: %i",
                    ressources.getRessourceAmmount(Ressources::food));
        ImGui::Text("Linemate: %i",
                    ressources.getRessourceAmmount(Ressources::linemate));
        ImGui::Text("Deraumere: %i",
                    ressources.getRessourceAmmount(Ressources::deraumere));
        ImGui::Text("Sibur: %i",
                    ressources.getRessourceAmmount(Ressources::sibur));
        ImGui::Text("Mendiane: %i",
                    ressources.getRessourceAmmount(Ressources::mendiane));
        ImGui::Text("Phiras: %i",
                    ressources.getRessourceAmmount(Ressources::phiras));
        ImGui::Text("Thystame: %i",
                    ressources.getRessourceAmmount(Ressources::thystame));
        ImGui::End();
    }

    ImGui::Begin("Game Info");
    ImGui::Text("Teams:");
    for (auto const &[name, _] : gameInfos_.get().getTeamsLoc()) {
        ImGui::Text("%s", name.c_str());
    }

    ImGui::Text("Broadcasts:");
    for (auto const &i : gameInfos_.get().getBroadcastsLoc()) {
        ImGui::Text("%s", i.c_str());
    }

    ImGui::Text("Server Messages:");
    for (auto const &i : gameInfos_.get().getServerMessages()) {
        ImGui::Text("%s", i.c_str());
    }
    ImGui::End();

    rlImGuiEnd();
    this->gameInfos_.get().updateTileContent(this->selectedTile_.first,
                                             this->selectedTile_.second);
}
