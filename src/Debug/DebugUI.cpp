#include "DebugUI.h"

void DebugUI::Create(DebugUI &ui, Window &window)
{
    ImGui::CreateContext();
    ImGui_ImplSDL3_InitForOpenGL(window.handle, window.context);
    ImGui_ImplOpenGL3_Init("#version 330");
    ui.ready = true;
}

void DebugUI::Begin()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
}

void DebugUI::End()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void DebugUI::Destroy(DebugUI &ui)
{
    if (ui.ready) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL3_Shutdown();
        ImGui::DestroyContext();
    }
    ui.ready = false;
}
