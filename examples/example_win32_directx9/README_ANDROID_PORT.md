# Android Port - UI Renderer

This is an Android-compatible port of the ImGui UI, removing all Windows-specific APIs and using OpenGL ES 3.0 for rendering.

## Changes Made

### 1. Removed Windows APIs
- Removed all Windows-specific includes (`windows.h`, `d3d9.h`, `d3dx9tex.h`, `tchar.h`)
- Removed Windows functions:
  - `GetSystemMetrics()` - replaced with configurable screen size
  - `GetAsyncKeyState()` - removed key listener (VK_INSERT toggle)
  - Windows message handling (`WndProc`, `PeekMessage`, etc.)
  - DirectX 9 device creation and management

### 2. Replaced DirectX 9 with OpenGL ES 3.0
- Changed from `IDirect3DTexture9*` to `GLuint` for texture handles
- Replaced `D3DXCreateTextureFromFileInMemoryEx()` with OpenGL texture loading using `stb_image.h`
- Updated texture binding for ImGui to use OpenGL texture IDs
- Implemented proper OpenGL texture creation with filtering and wrapping modes

### 3. Split UI into Separate Files

#### `ui_renderer.h`
Contains:
- Texture structure (`UIRenderer::Textures`)
- Font structure (`UIRenderer::Fonts`)
- UI state structure (`UIRenderer::UIState`)
- Function declarations for all UI components

#### `ui_renderer.cpp`
Contains:
- Implementation of all UI rendering functions
- Particle system logic
- Tab rendering
- User info display
- Decorations and backgrounds

### 4. Removed Key Listeners
- Removed `GetAsyncKeyState(VK_INSERT)` toggle functionality
- Added `ToggleVisibility()` function that can be called externally from Android input handlers
- UI visibility is now controlled programmatically instead of polling keyboard state

### 5. Kept OpenGL Texture Loading
- Implemented `LoadTextureFromMemory()` function using `stb_image.h`
- Textures are loaded from byte arrays in memory
- Proper OpenGL ES 3.0 texture creation with:
  - Linear filtering
  - Clamp to edge wrapping
  - RGBA format support

## File Structure

```
ui_renderer.h              - Header file with declarations
ui_renderer.cpp            - Implementation of UI rendering
main_android.cpp           - Android-compatible main loop
android_integration_example.cpp - JNI integration example
```

## Integration Guide

### Basic Usage

```cpp
#include "ui_renderer.h"

// Initialize
UIRenderer::UIState state;
UIRenderer::Textures textures;
UIRenderer::Fonts fonts;

ImGuiIO& io = ImGui::GetIO();
InitializeUI(io, ImVec2(1920, 1080), 1.0f);

// In render loop
RenderUI(ImVec2(1920, 1080));

// Toggle visibility (e.g., from button press)
UIRenderer::ToggleVisibility(state);

// Cleanup
ShutdownUI();
```

### Android JNI Integration

See `android_integration_example.cpp` for a complete JNI integration example.

Key functions:
- `nativeInit()` - Initialize ImGui and UI
- `nativeRender()` - Main render loop
- `nativeShutdown()` - Cleanup resources
- `nativeToggleUI()` - Toggle UI visibility
- `nativeTouchEvent()` - Handle touch input
- `nativeResize()` - Handle screen rotation/resize

### Required ImGui Backends

For Android integration, you need:
- `imgui_impl_android.h/cpp` - Android platform backend
- `imgui_impl_opengl3.h/cpp` - OpenGL ES 3.0 renderer backend

### Dependencies

- ImGui core library
- OpenGL ES 3.0
- `stb_image.h` for texture loading (included in ImGui repository)

### Shader Version

Use OpenGL ES 3.0 shader version:
```cpp
ImGui_ImplOpenGL3_Init("#version 300 es");
```

## Features Preserved

✓ All UI rendering functionality  
✓ Particle system  
✓ Tab navigation  
✓ User info display  
✓ Custom decorations  
✓ Texture rendering  
✓ Alpha animations  
✓ DPI scaling support  

## Features Removed

✗ Windows API dependencies  
✗ DirectX 9 rendering  
✗ Keyboard polling (VK_INSERT)  
✗ Windows-specific font loading from system directories  
✗ Windows message loop  

## Screen Size Configuration

The screen size is now configurable and passed to the UI:

```cpp
// Set your screen size
ImVec2 screenSize(1920, 1080);
g_ui_state.screen_size = screenSize;

// Or get from display
ImGuiIO& io = ImGui::GetIO();
ImVec2 screenSize = io.DisplaySize;
```

## Texture Loading

Textures can be loaded conditionally if byte arrays are defined:

```cpp
#ifdef INCLUDE_BYTE_ARRAYS
    // Load from memory
    LoadTextureFromMemory(bg_one, sizeof(bg_one), &g_textures.bgs, 1920, 1080);
#endif
```

If you don't have byte arrays defined, the UI will still render but without textures.

## Notes

- The particle system uses `rand()` for random positioning - seed is initialized in `Initialize()`
- All coordinates are DPI-scaled for high-resolution displays
- The UI uses alpha blending for smooth fade in/out animations
- Font loading falls back to ImGui default font if custom fonts are not available

## Building for Android

1. Set up Android NDK in your project
2. Add OpenGL ES 3.0 to your manifest:
   ```xml
   <uses-feature android:glEsVersion="0x00030000" android:required="true" />
   ```
3. Include the UI renderer files in your CMakeLists.txt or Android.mk
4. Link against GLESv3

Example CMakeLists.txt snippet:
```cmake
add_library(native-lib SHARED
    ui_renderer.cpp
    main_android.cpp
    android_integration_example.cpp
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_android.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

target_link_libraries(native-lib
    android
    log
    GLESv3
)
```

## Testing

The UI can be toggled programmatically by calling `ToggleUIVisibility()` from your input handler, replacing the Windows INSERT key functionality.
