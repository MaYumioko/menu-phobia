// Dear ImGui: Android-compatible application with OpenGL ES
// Ported from DirectX 9 version, removing all Windows APIs

#define IMGUI_DEFINE_MATH_OPERATORS

#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_android.h"
#include <GLES3/gl3.h>
#include <vector>
#include <string>

#include "globals.h"
#include "custom.h"
#include "imgui_custom_widgets.h"
#include "ui_renderer.h"

#define STB_IMAGE_IMPLEMENTATION
#include "../../stb_image.h"

// Include byte arrays for textures and fonts
#define INCLUDE_BYTE_ARRAYS
#include "bytearray.h"

// UI State and Resources
static UIRenderer::UIState g_ui_state;
static UIRenderer::Textures g_textures;
static UIRenderer::Fonts g_fonts;

// Forward declarations
bool LoadTextureFromMemory(const unsigned char* data, int data_size, GLuint* out_texture, int width, int height);
void CleanupResources();

// Helper function to load OpenGL texture from memory
bool LoadTextureFromMemory(const unsigned char* data, int data_size, GLuint* out_texture, int width, int height)
{
    int image_width = width;
    int image_height = height;
    int channels = 0;
    
    unsigned char* image_data = stbi_load_from_memory(data, data_size, &image_width, &image_height, &channels, 4);
    if (image_data == nullptr)
        return false;

    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image_width, image_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);
    
    stbi_image_free(image_data);
    
    *out_texture = texture;
    return true;
}

void CleanupResources()
{
    if (g_textures.bgs != 0)
        glDeleteTextures(1, &g_textures.bgs);
    if (g_textures.logo != 0)
        glDeleteTextures(1, &g_textures.logo);
    if (g_textures.logotwo != 0)
        glDeleteTextures(1, &g_textures.logotwo);
    if (g_textures.foto_user != 0)
        glDeleteTextures(1, &g_textures.foto_user);
}

// Main initialization function
void InitializeUI(ImGuiIO& io, const ImVec2& screenSize, float dpiScale)
{
    // Setup Dear ImGui style
    ImGui::StyleColorsDark();

    auto& style = ImGui::GetStyle();
    style.FramePadding = ImVec2(1, 0);
    style.FrameRounding = 3;
    style.WindowBorderSize = 0;
    style.ScrollbarRounding = 3;
    style.ScrollbarSize = 5;

    // Load Fonts
    ImFontConfig font_config;
    font_config.PixelSnapH = false;
    font_config.OversampleH = 5;
    font_config.OversampleV = 5;
    font_config.RasterizerMultiply = 1.2f;

    static const ImWchar ranges[] =
    {
        0x0020, 0x00FF, // Basic Latin + Latin Supplement
        0x0400, 0x052F, // Cyrillic + Cyrillic Supplement
        0x2DE0, 0x2DFF, // Cyrillic Extended-A
        0xA640, 0xA69F, // Cyrillic Extended-B
        0xE000, 0xE226, // icons
        0,
    };

    font_config.GlyphRanges = ranges;

#ifdef INCLUDE_BYTE_ARRAYS
    // Load fonts from memory if byte arrays are available
    io.Fonts->AddFontFromMemoryTTF(poppin_font, sizeof(poppin_font), 16, &font_config, ranges);
    g_fonts.tab_title = io.Fonts->AddFontDefault(&font_config);
    g_fonts.font_icon = io.Fonts->AddFontFromMemoryTTF(icon_font, sizeof(icon_font), 25.0f, &font_config, ranges);
    g_fonts.poppins = io.Fonts->AddFontFromMemoryTTF(poppin_font, sizeof(poppin_font), 25.0f, &font_config, ranges);
#else
    // Fallback to default font
    g_fonts.tab_title = io.Fonts->AddFontDefault(&font_config);
    g_fonts.font_icon = io.Fonts->AddFontDefault(&font_config);
    g_fonts.poppins = io.Fonts->AddFontDefault(&font_config);
#endif

    // Initialize UI state
    g_ui_state.screen_size = screenSize;
    g_ui_state.dpi_scale = dpiScale;
    UIRenderer::Initialize(g_textures, g_fonts, screenSize, dpiScale);

#ifdef INCLUDE_BYTE_ARRAYS
    // Load textures from memory if byte arrays are available
    if (g_textures.bgs == 0)
        LoadTextureFromMemory(bg_one, sizeof(bg_one), &g_textures.bgs, 1920, 1080);

    if (g_textures.logo == 0)
        LoadTextureFromMemory(logo_one, sizeof(logo_one), &g_textures.logo, 120, 25);

    if (g_textures.logotwo == 0)
        LoadTextureFromMemory(logo_two, sizeof(logo_two), &g_textures.logotwo, 85, 98);

    if (g_textures.foto_user == 0)
        LoadTextureFromMemory(user, sizeof(user), &g_textures.foto_user, 28, 28);
#endif
}

// Main render function
void RenderUI(const ImVec2& screenSize)
{
    // Render background
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(-1, -1));
    ImGui::SetNextWindowSizeConstraints(screenSize, screenSize);
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::Begin("bg", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | 
                                ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoBringToFrontOnFocus);
    {
        if (g_textures.bgs != 0)
        {
            auto Render = ImGui::GetWindowDrawList();
            ImVec2 p = ImGui::GetWindowPos();
            Render->AddImage((void*)(intptr_t)g_textures.bgs, p, ImVec2(p.x + screenSize.x, p.y + screenSize.y));
        }
    }
    ImGui::End();
    ImGui::PopStyleVar();

    // Render main UI
    UIRenderer::Render(g_ui_state, g_textures, g_fonts);
}

// Cleanup function
void ShutdownUI()
{
    UIRenderer::Cleanup(g_textures);
    CleanupResources();
    ImGui::DestroyContext();
}

// External function to toggle UI visibility (call from your input handler)
void ToggleUIVisibility()
{
    UIRenderer::ToggleVisibility(g_ui_state);
}

// Example main loop integration for Android
// This would be called from your Android activity's render loop
void AndroidMainLoop()
{
    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame();
    ImGui::NewFrame();

    // Get screen dimensions from ImGuiIO
    ImGuiIO& io = ImGui::GetIO();
    ImVec2 screenSize = io.DisplaySize;

    // Render UI
    RenderUI(screenSize);

    // Rendering
    ImGui::EndFrame();
    ImGui::Render();
    
    // Clear screen
    glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Render ImGui draw data
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

// Note: For Android integration, you would typically initialize in the JNI layer:
// 
// In your Android app (Java/Kotlin side):
// - Create an OpenGL ES 3.0 surface
// - Call native initialization function
// - Call AndroidMainLoop() in your render loop
// 
// Example JNI functions:
// 
// extern "C" JNIEXPORT void JNICALL
// Java_com_yourapp_MainActivity_nativeInit(JNIEnv* env, jobject obj, jint width, jint height)
// {
//     ImGui::CreateContext();
//     ImGuiIO& io = ImGui::GetIO();
//     
//     ImGui_ImplAndroid_Init();
//     ImGui_ImplOpenGL3_Init("#version 300 es");
//     
//     InitializeUI(io, ImVec2(width, height), 1.0f);
// }
//
// extern "C" JNIEXPORT void JNICALL
// Java_com_yourapp_MainActivity_nativeRender(JNIEnv* env, jobject obj)
// {
//     AndroidMainLoop();
// }
//
// extern "C" JNIEXPORT void JNICALL
// Java_com_yourapp_MainActivity_nativeShutdown(JNIEnv* env, jobject obj)
// {
//     ShutdownUI();
//     ImGui_ImplOpenGL3_Shutdown();
//     ImGui_ImplAndroid_Shutdown();
// }
//
// extern "C" JNIEXPORT void JNICALL
// Java_com_yourapp_MainActivity_nativeToggleUI(JNIEnv* env, jobject obj)
// {
//     ToggleUIVisibility();
// }
