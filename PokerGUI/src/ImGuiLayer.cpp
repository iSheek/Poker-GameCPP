/**
 * @file ImGuiLayer.cpp
 * @brief File containing definition of ImGuiLayer class' functions
 */

#include "ImGuiLayer.h"

constexpr const char* GLSL_VERSION = "#version 330 core";

ImGuiLayer::ImGuiLayer(const AppWindow& appWindow)
{
    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); //(void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls

    // Setup Dear ImGui style
    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    //ImGui::StyleColorsLight();
    style.FontSizeBase = 13.0f;           // Default to 13.0f when unspecified, which allows crisp legacy font for non-4K screens.
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;

    // not using DPI so system scaling doesnt affect text

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(appWindow.getWindowPtr(), true);
    ImGui_ImplOpenGL3_Init(GLSL_VERSION);
}
