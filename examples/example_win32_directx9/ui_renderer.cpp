#include "ui_renderer.h"
#include "imgui_custom_widgets.h"
#include "globals.h"

#include <cstdlib>
#include <ctime>

namespace UIRenderer
{
    // Particle system state
    struct ParticleSystem
    {
        ImVec2 pos[100];
        ImVec2 target_pos[100];
        float speed[100];
        float radius[100];
        bool initialized;

        ParticleSystem() : initialized(false)
        {
            for (int i = 0; i < 100; i++)
            {
                pos[i] = ImVec2(0, 0);
                target_pos[i] = ImVec2(0, 0);
                speed[i] = 0.0f;
                radius[i] = 0.0f;
            }
        }
    };

    static ParticleSystem g_particles;

    void Initialize(Textures& textures, Fonts& fonts, const ImVec2& screenSize, float dpiScale)
    {
        srand(static_cast<unsigned int>(time(nullptr)));
        g_particles.initialized = false;
    }

    void Cleanup(Textures& textures)
    {
        // OpenGL texture cleanup would go here
        // glDeleteTextures(1, &textures.bgs);
        // etc.
    }

    bool LoadTextureFromMemory(const unsigned char* data, int dataSize, int width, int height, GLuint* outTexture)
    {
        // This is a placeholder for OpenGL texture loading
        // In actual implementation, use stb_image to decode the image data
        // and create an OpenGL texture
        
        // Example implementation:
        // unsigned char* image_data = stbi_load_from_memory(data, dataSize, &width, &height, &channels, 4);
        // if (!image_data) return false;
        //
        // glGenTextures(1, outTexture);
        // glBindTexture(GL_TEXTURE_2D, *outTexture);
        // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        // glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);
        // stbi_image_free(image_data);
        
        return true;
    }

    void RageTab()
    {
        ImGui::SetCursorPos(ImVec2(169, 38));
        ImGui::MenuChild("Override config", ImVec2(320, 57));
        {
            const char* type[] = { "Auto Snipers (G3SG1, SCAR-20, SC...)", "Types", "Select" };
            static int combo = 0;
 
            ImGui::Combo(" ", &combo, type, IM_ARRAYSIZE(type));
        }
        ImGui::EndChild();

        ImGui::SetCursorPos(ImVec2(169, 134));
        ImGui::MenuChild("General", ImVec2(320, 240));
        {
            static bool active = true;
            static bool inactive = false;

            ImGui::Spacing();
            ImGui::Checkbox("Enable Particles", &particles);

            static int procent = 60;
            ImGui::SliderInt("Fov", &procent, 0, 100, "%d%%");

            ImGui::Checkbox("Autofire", &inactive);
            ImGui::Checkbox("Autowall", &active);
            ImGui::Checkbox("Silent aim", &active);
            ImGui::Checkbox("Quick peek", &active);
        }
        ImGui::EndChild();

        ImGui::SetCursorPos(ImVec2(169, 413));
        ImGui::MenuChild("Exploits", ImVec2(320, 107));
        {
            static bool active = true;
            static bool inactive = false;

            ImGui::Spacing();
            ImGui::Checkbox("Lag Peek", &active);
            ImGui::Checkbox("Hide Shots", &active);
            ImGui::Checkbox("Double Tab", &active);
        }
        ImGui::EndChild();

        ImGui::SetCursorPos(ImVec2(505, 38));
        ImGui::MenuChild("Accuracy", ImVec2(320, 286));
        {
            static bool active = true;
            static bool inactive = false;

            const char* type[] = { "Type", "Types", "Select" };
            static int combo = 0;

            ImGui::Spacing();
            ImGui::Checkbox("Automatic stop", &active);

            ImGui::Combo("Combo", &combo, type, IM_ARRAYSIZE(type));

            ImGui::Checkbox("Hitchance", &active);

            static int procentw = 60;
            ImGui::SliderInt("Hitchance value", &procentw, 0, 100, "%d%%");

            static int procente = 20;
            ImGui::SliderInt("Damage value", &procente, 0, 100, "%d%%");

            static int procent = 56;
            ImGui::SliderInt("Damage override value", &procent, 0, 100, "%d%%");
        }
        ImGui::EndChild();

        ImGui::SetCursorPos(ImVec2(505, 363));
        ImGui::MenuChild("Misc", ImVec2(320, 157));
        {
            static bool active = true;
            static bool inactive = false;

            ImGui::Spacing();
            ImGui::Checkbox("Prefer a pont", &inactive);
            ImGui::Checkbox("Prefer body aim", &active);
            ImGui::Checkbox("ignore limbs when moving", &active);
        }
        ImGui::EndChild();
    }

    void Particles(const ImVec2& screenSize)
    {
        if (!particles)
            return;

        for (int i = 1; i < 50; i++)
        {
            if (g_particles.pos[i].x == 0 || g_particles.pos[i].y == 0)
            {
                g_particles.pos[i].x = static_cast<float>(rand() % static_cast<int>(screenSize.x) + 1);
                g_particles.pos[i].y = 15.0f;
                g_particles.speed[i] = 1.0f + static_cast<float>(rand() % 25);
                g_particles.radius[i] = static_cast<float>(rand() % 4);

                g_particles.target_pos[i].x = static_cast<float>(rand() % static_cast<int>(screenSize.x));
                g_particles.target_pos[i].y = screenSize.y * 2.0f;
            }

            g_particles.pos[i] = ImLerp(g_particles.pos[i], g_particles.target_pos[i], 
                                        ImGui::GetIO().DeltaTime * (g_particles.speed[i] / 60.0f));

            if (g_particles.pos[i].y > screenSize.y)
            {
                g_particles.pos[i].x = 0;
                g_particles.pos[i].y = 0;
            }

            ImGui::GetWindowDrawList()->AddCircleFilled(g_particles.pos[i], g_particles.radius[i], 
                                                        ImColor(174, 139, 148, 255 / 2));
        }
    }

    void RenderTab(UIState& state, const Fonts& fonts)
    {
        auto draw = ImGui::GetWindowDrawList();
        ImVec2 pos = ImGui::GetWindowPos();

        draw->AddText(fonts.poppins, 17, ImVec2(pos.x + 13, pos.y + 81), 
                     ImColor(105, 105, 105, int(255 * ImGui::GetStyle().Alpha)), "Aimbot");
        draw->AddText(fonts.poppins, 17, ImVec2(pos.x + 13, pos.y + 210), 
                     ImColor(105, 105, 105, int(255 * ImGui::GetStyle().Alpha)), "Visuals");
        draw->AddText(fonts.poppins, 17, ImVec2(pos.x + 13, pos.y + 348), 
                     ImColor(105, 105, 105, int(255 * ImGui::GetStyle().Alpha)), "Miscellaneous");

        ImGui::SetCursorPos(ImVec2(13, 99));
        if (ImGui::Rendertab("r", "Legit Bot", !state.m_tabs)) state.m_tabs = 0;

        ImGui::SetCursorPos(ImVec2(13, 136));
        if (ImGui::Rendertab("e", "Rage Bot", state.m_tabs == 1)) state.m_tabs = 1;

        ImGui::SetCursorPos(ImVec2(13, 174));
        if (ImGui::Rendertab("a", "Anti-Aims", state.m_tabs == 2)) state.m_tabs = 2;

        ImGui::SetCursorPos(ImVec2(13, 228));
        if (ImGui::Rendertab("x", "Players", state.m_tabs == 3)) state.m_tabs = 3;

        ImGui::SetCursorPos(ImVec2(13, 266));
        if (ImGui::Rendertab("w", "World", state.m_tabs == 4)) state.m_tabs = 4;

        ImGui::SetCursorPos(ImVec2(13, 304));
        if (ImGui::Rendertab("v", "View", state.m_tabs == 5)) state.m_tabs = 5;

        ImGui::SetCursorPos(ImVec2(13, 369));
        if (ImGui::Rendertab("z", "Main", state.m_tabs == 6)) state.m_tabs = 6;

        ImGui::SetCursorPos(ImVec2(13, 407));
        if (ImGui::Rendertab("s", "Inventory", state.m_tabs == 7)) state.m_tabs = 7;

        ImGui::SetCursorPos(ImVec2(13, 445));
        if (ImGui::Rendertab("c", "Configs", state.m_tabs == 8)) state.m_tabs = 8;

        switch (state.m_tabs)
        {
        case 0: RageTab(); break;
        case 1: break;
        case 2: break;
        case 3: break;
        case 4: break;
        case 5: break;
        }
    }

    void UserInfo(const Textures& textures)
    {
        auto draw = ImGui::GetWindowDrawList();
        ImVec2 pos = ImGui::GetWindowPos();

        draw->AddRectFilled(ImVec2(pos.x + 9, pos.y + 486), ImVec2(pos.x + 152, pos.y + 523), 
                           ImColor(41, 41, 41, int(255 * ImGui::GetStyle().Alpha)), 5.0f, ImDrawCornerFlags_All);
        draw->AddRect(ImVec2(pos.x + 9, pos.y + 486), ImVec2(pos.x + 152, pos.y + 523), 
                     ImColor(50, 50, 50, int(255 * ImGui::GetStyle().Alpha)), 5.0f, ImDrawCornerFlags_All, 1);

        ImDrawList::AddColoredTextEx(draw, ImVec2(pos.x + 49, pos.y + 488), 
                            ImColor(105, 105, 105, int(255 * ImGui::GetStyle().Alpha)), 
                            ImColor(255, 255, 255, int(255 * ImGui::GetStyle().Alpha)), 
                            "(bouy)");
        ImDrawList::AddColoredTextEx(draw, ImVec2(pos.x + 49, pos.y + 503), 
                            ImColor(105, 105, 105, int(255 * ImGui::GetStyle().Alpha)), 
                            ImColor(255, 255, 255, int(255 * ImGui::GetStyle().Alpha)), 
                            "Till: (25.09.2023)");

        if (textures.foto_user != 0)
        {
            ImGui::SetCursorPos(ImVec2(15, 490));
            ImGui::Image((void*)(intptr_t)textures.foto_user, ImVec2(28, 28));
        }
    }

    void Decoration(const Textures& textures)
    {
        auto draw = ImGui::GetWindowDrawList();
        ImVec2 pos = ImGui::GetWindowPos();

        draw->AddRectFilled(ImVec2(pos.x, pos.y), ImVec2(pos.x + 161, pos.y + 535), 
                           ImColor(32, 32, 32, int(255 * ImGui::GetStyle().Alpha)), 10.0f, ImDrawCornerFlags_Left);
        draw->AddRect(ImVec2(pos.x, pos.y), ImVec2(pos.x + 161, pos.y + 535), 
                     ImColor(50, 50, 50, int(255 * ImGui::GetStyle().Alpha)), 10.0f, ImDrawCornerFlags_Left, 1);

        draw->AddRectFilled(ImVec2(pos.x + 160, pos.y), ImVec2(pos.x + 838, pos.y + 535), 
                           ImColor(26, 26, 26, int(255 * ImGui::GetStyle().Alpha)), 10.0f, ImDrawCornerFlags_Right);
        draw->AddRect(ImVec2(pos.x + 160, pos.y), ImVec2(pos.x + 838, pos.y + 535), 
                     ImColor(50, 50, 50, int(255 * ImGui::GetStyle().Alpha)), 10.0f, ImDrawCornerFlags_Right, 1);

        if (textures.logo != 0)
        {
            ImGui::SetCursorPos(ImVec2(23, 30));
            ImGui::Image((void*)(intptr_t)textures.logo, ImVec2(120, 25.1f));
        }

        if (textures.logotwo != 0)
        {
            ImGui::SetCursorPos(ImVec2(36, -7));
            ImGui::Image((void*)(intptr_t)textures.logotwo, ImVec2(85, 98));
        }
    }

    void ToggleVisibility(UIState& state)
    {
        state.toggled = !state.toggled;
    }

    void Render(UIState& state, const Textures& textures, const Fonts& fonts)
    {
        state.open_alpha = ImClamp(state.open_alpha + (2.0f * ImGui::GetIO().DeltaTime * (state.toggled ? 1.5f : -1.5f)), 
                                   0.0f, 1.0f);
        
        if (state.open_alpha > 0.01f)
        {
            ImGui::SetNextWindowSize(ImVec2(838 * state.dpi_scale, 535 * state.dpi_scale));
            ImGui::PushStyleVar(ImGuiStyleVar_Alpha, state.open_alpha);
            ImGui::Begin("Dear ImGui", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBackground);
            {
                Decoration(textures);
                RenderTab(state, fonts);
                UserInfo(textures);
                Particles(state.screen_size);
            }
            ImGui::End();
            ImGui::PopStyleVar();
        }
    }
}
