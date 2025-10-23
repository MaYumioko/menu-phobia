#pragma once

#include "imgui.h"
#include "imgui_internal.h"

// Custom ImGui widgets and extensions

namespace ImGui
{
    // Custom child window with styled background
    bool MenuChild(const char* label, const ImVec2& size);
    
    // Custom tab button with animations
    bool Rendertab(const char* icon, const char* label, bool selected);
}

namespace ImDrawList
{
    // Custom colored text renderer
    void AddColoredTextEx(ImDrawList* drawList, const ImVec2& pos, ImU32 color1, ImU32 color2, const char* text);
}

// Extension method for ImDrawList
inline void ImDrawList::AddColoredText(const ImVec2& pos, ImU32 color1, ImU32 color2, const char* text)
{
    ImDrawList::AddColoredTextEx(this, pos, color1, color2, text);
}
