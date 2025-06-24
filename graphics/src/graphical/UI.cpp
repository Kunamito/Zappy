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

    Ressources ressources;

    try {
        ressources = tiles.value()
                         .at(selectedTile_.first)
                         .at(selectedTile_.second)
                         .getRessources();
    } catch (std::out_of_range &e) {
        return;
    }

    rlImGuiBegin();
    ImGuiIO &io = ImGui::GetIO();

    ImGui::Text("Selected: %i %i", this->selectedTile_.first,
                this->selectedTile_.second);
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

    rlImGuiEnd();
    this->gameInfos_.get().updateTileContent(this->selectedTile_.first,
                                             this->selectedTile_.second);
}
