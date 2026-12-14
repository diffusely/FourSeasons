#pragma once

#include "Platform/Window.h"
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_opengl3.h>

struct DebugUI
{
    bool ready = false;

    static void Create(DebugUI& ui, Window& window);
    static void Begin();
    static void End();

    static void Destroy(DebugUI& ui);
};