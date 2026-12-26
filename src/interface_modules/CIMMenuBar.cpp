#include "../../include/interface_modules/CIMMenuBar.h"

#include "imgui.h"
#include <nfd.h>

#include <iostream>
#include <string>

static std::string strCIMMenuBarOpenFileDialog() {
    std::string result;
    if (NFD_Init() != NFD_OKAY) return result;

    nfdu8char_t* path = nullptr;
    // Aucun filtre : tous les fichiers sont sélectionnables
    if (NFD_OpenDialogU8(&path, nullptr, 0, nullptr) == NFD_OKAY) {
        result = path;
        NFD_FreePathU8(path);
    }

    NFD_Quit();
    return result;
}

//Test menubar + file explorer
void CIMMenuBar::CIMMenuBarInterfaceModule(CEngine& engine, CEngineInterface& ui) {
    ImGui::BeginMainMenuBar();
    if (ImGui::BeginMenu("Menu")) {
        if (ImGui::MenuItem("Open file", "Ctrl+O")) {
            std::string pathFile = strCIMMenuBarOpenFileDialog();
            std::cout << "path file : " << pathFile << std::endl;
        }
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Project")) {
        if (ImGui::MenuItem("Add")) {
        }
        ImGui::EndMenu();
    }
    if (ImGui::BeginMenu("Window")) {
        if (ImGui::MenuItem("Script Editor")) {
            ui.bEGIScriptEditorON = !ui.bEGIScriptEditorON;
        }
        ImGui::EndMenu();
    }
    ImGui::EndMainMenuBar();
}