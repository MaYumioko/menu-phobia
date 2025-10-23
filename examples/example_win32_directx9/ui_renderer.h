#pragma once

#include "imgui.h"
#include "imgui_internal.h"
#include <vector>

// OpenGL texture type for Android compatibility
typedef unsigned int GLuint;

// UI Configuration
#define ALPHA (ImGuiColorEditFlags_AlphaPreview | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_InputRGB | ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_PickerHueBar)
#define NO_ALPHA (ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_NoAlpha | ImGuiColorEditFlags_InputRGB | ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_PickerHueBar)

namespace UIRenderer
{
    // Texture handles (OpenGL)
    struct Textures
    {
        GLuint bgs;
        GLuint logo;
        GLuint logotwo;
        GLuint foto_user;

        Textures() : bgs(0), logo(0), logotwo(0), foto_user(0) {}
    };

    // Font handles
    struct Fonts
    {
        ImFont* tab_title;
        ImFont* font_icon;
        ImFont* poppins;

        Fonts() : tab_title(nullptr), font_icon(nullptr), poppins(nullptr) {}
    };

    // UI State
    struct UIState
    {
        int m_tabs;
        bool toggled;
        float open_alpha;
        ImVec2 screen_size;
        float dpi_scale;

        UIState() : m_tabs(0), toggled(true), open_alpha(0.0f), screen_size(1920, 1080), dpi_scale(1.0f) {}
    };

    // Initialize UI resources
    void Initialize(Textures& textures, Fonts& fonts, const ImVec2& screenSize, float dpiScale = 1.0f);
    
    // Cleanup UI resources
    void Cleanup(Textures& textures);

    // Load textures from memory (OpenGL)
    bool LoadTextureFromMemory(const unsigned char* data, int dataSize, int width, int height, GLuint* outTexture);

    // Main render function
    void Render(UIState& state, const Textures& textures, const Fonts& fonts);

    // Individual UI components
    void RageTab();
    void Particles(const ImVec2& screenSize);
    void RenderTab(UIState& state, const Fonts& fonts);
    void UserInfo(const Textures& textures);
    void Decoration(const Textures& textures);

    // Toggle visibility (call this from external input handler)
    void ToggleVisibility(UIState& state);
}
