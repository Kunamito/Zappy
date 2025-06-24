/*
** EPITECH PROJECT, 2025
** Zappy
** File description:
** UI
*/

#include "graphical/Core.hpp"
#include "imgui.h"
#include "rlImGui.h"

void Core::updateUI(void) {
    std::optional<std::vector<std::vector<Tile>>> tiles =
        gameInfos_.get().getTiles();

    if (!this->window_.isCrossair_()) return;
    if (!tiles.has_value()) return;

    this->gameInfos_.get().updateTileContent(this->selectedTile_.first,
                                             this->selectedTile_.second);

    Ressources ressources = tiles.value()
                                .at(selectedTile_.first)
                                .at(selectedTile_.second)
                                .getRessources();

    DrawText(TextFormat("Selected: %i %i", this->selectedTile_.first,
                        this->selectedTile_.second),
             10, 5, 25, DARKGREEN);
    DrawText(TextFormat("Food: %i",
                        ressources.getRessourceAmmount(Ressources::food)),
             10, 30, 25, BLACK);
    DrawText(TextFormat("Linemate: %i",
                        ressources.getRessourceAmmount(Ressources::linemate)),
             10, 55, 25, BLACK);
    DrawText(TextFormat("Deraumere: %i",
                        ressources.getRessourceAmmount(Ressources::deraumere)),
             10, 80, 25, BLACK);
    DrawText(TextFormat("Sibur: %i",
                        ressources.getRessourceAmmount(Ressources::sibur)),
             10, 105, 25, BLACK);
    DrawText(TextFormat("Mendiane: %i",
                        ressources.getRessourceAmmount(Ressources::mendiane)),
             10, 130, 25, BLACK);
    DrawText(TextFormat("Phiras: %i",
                        ressources.getRessourceAmmount(Ressources::phiras)),
             10, 155, 25, BLACK);
    DrawText(TextFormat("Thystame: %i",
                        ressources.getRessourceAmmount(Ressources::thystame)),
             10, 180, 25, BLACK);

    int screenWidth = GetScreenWidth();

    const char* playersText =
        TextFormat("Players: %i", this->gameInfos_.get().getPlayers()->size());
    DrawText(playersText, screenWidth - MeasureText(playersText, 25) - 10, 5,
             25, DARKGREEN);

    const char* mapSizeText =
        TextFormat("Map size: %i x %i", this->gameInfos_.get().getMapX(),
                   this->gameInfos_.get().getMapY());
    DrawText(mapSizeText, screenWidth - MeasureText(mapSizeText, 25) - 10, 30,
             25, DARKGREEN);
    rlImGuiBegin();
    ImGuiIO& io = ImGui::GetIO();
    ImGui::Text("hello world");
    rlImGuiEnd();
}
