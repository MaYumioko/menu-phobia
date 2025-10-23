#include "imgui_custom_widgets.h"
#include <map>
#include <string>

// Animation state for tabs
struct TabAnimation
{
    float label_anim;
    float hovered_anim;
    float active_anim;
    
    TabAnimation() : label_anim(0.6f), hovered_anim(0.0f), active_anim(0.0f) {}
};

static std::map<ImGuiID, TabAnimation> g_tab_animations;

namespace ImGui
{
    bool MenuChild(const char* label, const ImVec2& size)
    {
        ImGuiWindow* window = GetCurrentWindow();
        if (window->SkipItems)
            return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;

        // Create a styled child window
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.16f, 0.16f, 0.16f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 5.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 1.0f);
        
        bool result = ImGui::BeginChild(label, size, true, ImGuiWindowFlags_None);
        
        return result;
    }

    bool Rendertab(const char* icon, const char* label, bool selected)
    {
        ImGuiWindow* window = GetCurrentWindow();
        if (window->SkipItems)
            return false;

        ImGuiContext& g = *GImGui;
        const ImGuiStyle& style = g.Style;
        
        // Create unique ID from icon and label
        std::string id_str = std::string(icon) + "##" + label;
        const ImGuiID id = window->GetID(id_str.c_str());
        
        // Calculate sizes
        ImFont* icon_font = g.Font; // Use current font, should be icon font when calling this
        const ImVec2 label_size = CalcTextSize(label, NULL, true);
        const ImVec2 icon_size = CalcTextSize(icon, NULL, true);
        
        ImVec2 pos = window->DC.CursorPos;
        ImVec2 size(140, 30); // Tab button size
        
        const ImRect rect(pos, ImVec2(pos.x + size.x, pos.y + size.y));
        ItemSize(ImVec4(rect.Min.x, rect.Min.y, rect.Max.x, rect.Max.y), style.FramePadding.y);
        
        if (!ItemAdd(rect, id))
            return false;

        bool hovered, held;
        bool pressed = ButtonBehavior(rect, id, &hovered, &held, ImGuiButtonFlags_None);

        // Get or create animation state
        auto it_anim = g_tab_animations.find(id);
        if (it_anim == g_tab_animations.end())
        {
            g_tab_animations.insert({id, TabAnimation()});
            it_anim = g_tab_animations.find(id);
        }

        // Update animations
        float dt = ImGui::GetIO().DeltaTime;
        it_anim->second.label_anim = ImLerp(it_anim->second.label_anim, selected ? 0.0f : 0.6f, 0.05f * (1.0f - dt));
        it_anim->second.hovered_anim = ImLerp(it_anim->second.hovered_anim, hovered ? 0.2f : 0.0f, 0.03f * (1.0f - dt));
        it_anim->second.active_anim = ImLerp(it_anim->second.active_anim, selected ? 1.0f : 0.0f, 0.08f * (1.0f - dt));

        // Draw background when selected
        if (selected || hovered)
        {
            float alpha = selected ? it_anim->second.active_anim : it_anim->second.hovered_anim;
            window->DrawList->AddRectFilled(
                rect.Min,
                rect.Max,
                ImColor(0.2f, 0.2f, 0.2f, alpha * 0.5f),
                3.0f
            );
        }

        // Draw icon
        ImVec2 icon_pos((rect.Min.x + rect.Max.x) / 2.0f - (icon_size.x + label_size.x + 5) / 2.0f,
                       (rect.Min.y + rect.Max.y) / 2.0f - icon_size.y / 2.0f);
        
        float base_alpha = it_anim->second.label_anim + it_anim->second.hovered_anim;
        window->DrawList->AddText(icon_pos, ImColor(1.0f, 1.0f, 1.0f, base_alpha), icon);
        window->DrawList->AddText(icon_pos, ImColor(1.0f, 1.0f, 1.0f, it_anim->second.active_anim), icon);

        // Draw label
        ImVec2 label_pos(icon_pos.x + icon_size.x + 5,
                        (rect.Min.y + rect.Max.y) / 2.0f - label_size.y / 2.0f);
        
        window->DrawList->AddText(label_pos, ImColor(1.0f, 1.0f, 1.0f, base_alpha), label);
        window->DrawList->AddText(label_pos, ImColor(1.0f, 1.0f, 1.0f, it_anim->second.active_anim), label);

        return pressed;
    }
}

namespace ImDrawList
{
    void AddColoredTextEx(ImDrawList* drawList, const ImVec2& pos, ImU32 color1, ImU32 color2, const char* text)
    {
        if (!drawList || !text)
            return;

        // Find the substring in parentheses
        std::string str(text);
        size_t open_paren = str.find('(');
        size_t close_paren = str.find(')');

        if (open_paren == std::string::npos || close_paren == std::string::npos)
        {
            // No parentheses found, just draw normally
            drawList->AddText(pos, color1, text);
            return;
        }

        // Draw text before parentheses in color1
        if (open_paren > 0)
        {
            std::string before = str.substr(0, open_paren);
            drawList->AddText(pos, color1, before.c_str());
        }

        // Calculate position for parentheses content
        ImVec2 text_size = ImGui::CalcTextSize(str.substr(0, open_paren).c_str());
        ImVec2 paren_pos(pos.x + text_size.x, pos.y);

        // Draw parentheses and content in color2
        std::string paren_content = str.substr(open_paren, close_paren - open_paren + 1);
        drawList->AddText(paren_pos, color2, paren_content.c_str());

        // Draw text after parentheses in color1 if any
        if (close_paren + 1 < str.length())
        {
            ImVec2 paren_size = ImGui::CalcTextSize(paren_content.c_str());
            ImVec2 after_pos(paren_pos.x + paren_size.x, pos.y);
            std::string after = str.substr(close_paren + 1);
            drawList->AddText(after_pos, color1, after.c_str());
        }
    }
}
