// Android JNI Integration Example
// This file demonstrates how to integrate the ported UI with an Android application

#include <jni.h>
#include <android/log.h>
#include <GLES3/gl3.h>

#include "imgui.h"
#include "imgui_impl_android.h"
#include "imgui_impl_opengl3.h"

// Include our ported UI
extern void InitializeUI(ImGuiIO& io, const ImVec2& screenSize, float dpiScale);
extern void RenderUI(const ImVec2& screenSize);
extern void ShutdownUI();
extern void ToggleUIVisibility();

#define LOG_TAG "ImGuiNative"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// Global state
static bool g_Initialized = false;
static ImVec2 g_ScreenSize(1920, 1080);

// Initialize ImGui and our custom UI
extern "C" JNIEXPORT jboolean JNICALL
Java_com_example_imguidemo_MainActivity_nativeInit(JNIEnv* env, jobject obj, jint width, jint height, jfloat dpiScale)
{
    if (g_Initialized)
    {
        LOGE("nativeInit() called multiple times!");
        return JNI_FALSE;
    }

    g_ScreenSize = ImVec2(static_cast<float>(width), static_cast<float>(height));

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();

    // Disable ini file
    io.IniFilename = nullptr;

    // Setup Platform/Renderer backends
    ImGui_ImplAndroid_Init(nullptr);
    ImGui_ImplOpenGL3_Init("#version 300 es");

    // Initialize our custom UI
    InitializeUI(io, g_ScreenSize, dpiScale);

    g_Initialized = true;
    LOGI("ImGui initialized successfully: %dx%d, DPI: %.2f", width, height, dpiScale);

    return JNI_TRUE;
}

// Main render loop
extern "C" JNIEXPORT void JNICALL
Java_com_example_imguidemo_MainActivity_nativeRender(JNIEnv* env, jobject obj)
{
    if (!g_Initialized)
    {
        LOGE("nativeRender() called before initialization!");
        return;
    }

    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplAndroid_NewFrame();
    ImGui::NewFrame();

    // Update screen size from IO
    ImGuiIO& io = ImGui::GetIO();
    if (io.DisplaySize.x > 0 && io.DisplaySize.y > 0)
    {
        g_ScreenSize = io.DisplaySize;
    }

    // Render our custom UI
    RenderUI(g_ScreenSize);

    // Rendering
    ImGui::Render();
    
    glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

// Shutdown and cleanup
extern "C" JNIEXPORT void JNICALL
Java_com_example_imguidemo_MainActivity_nativeShutdown(JNIEnv* env, jobject obj)
{
    if (!g_Initialized)
    {
        LOGE("nativeShutdown() called before initialization!");
        return;
    }

    ShutdownUI();
    
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplAndroid_Shutdown();
    ImGui::DestroyContext();

    g_Initialized = false;
    LOGI("ImGui shutdown complete");
}

// Toggle UI visibility
extern "C" JNIEXPORT void JNICALL
Java_com_example_imguidemo_MainActivity_nativeToggleUI(JNIEnv* env, jobject obj)
{
    if (!g_Initialized)
    {
        LOGE("nativeToggleUI() called before initialization!");
        return;
    }

    ToggleUIVisibility();
    LOGI("UI visibility toggled");
}

// Handle touch input
extern "C" JNIEXPORT void JNICALL
Java_com_example_imguidemo_MainActivity_nativeTouchEvent(JNIEnv* env, jobject obj, 
    jint action, jfloat x, jfloat y)
{
    if (!g_Initialized)
        return;

    // Forward touch events to ImGui Android backend
    // The ImGui_ImplAndroid backend will handle this internally
    // You can also manually update ImGuiIO mouse position if needed
    ImGuiIO& io = ImGui::GetIO();
    
    switch (action)
    {
        case 0: // ACTION_DOWN
            io.MouseDown[0] = true;
            io.MousePos = ImVec2(x, y);
            break;
        case 1: // ACTION_UP
            io.MouseDown[0] = false;
            break;
        case 2: // ACTION_MOVE
            io.MousePos = ImVec2(x, y);
            break;
    }
}

// Handle window resize
extern "C" JNIEXPORT void JNICALL
Java_com_example_imguidemo_MainActivity_nativeResize(JNIEnv* env, jobject obj, 
    jint width, jint height)
{
    if (!g_Initialized)
        return;

    g_ScreenSize = ImVec2(static_cast<float>(width), static_cast<float>(height));
    
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = g_ScreenSize;

    LOGI("Screen resized to: %dx%d", width, height);
}
