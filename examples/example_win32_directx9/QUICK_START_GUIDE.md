# Quick Start Guide - Android UI Port

## 快速开始指南

本指南将帮助您快速将移植后的ImGui UI集成到Android项目中。

## 📁 文件说明 (Files Overview)

### 核心UI文件 (Core UI Files) - 必需
| 文件 | 说明 |
|------|------|
| `ui_renderer.h` | UI渲染器头文件 |
| `ui_renderer.cpp` | UI渲染器实现 |
| `imgui_custom_widgets.h` | 自定义控件头文件 |
| `imgui_custom_widgets.cpp` | 自定义控件实现 |
| `globals.h` | 全局变量定义 |
| `bytearray.h` | 字体和纹理数据 |

### 集成文件 (Integration Files) - 必需
| 文件 | 说明 |
|------|------|
| `main_android.cpp` | Android主循环实现 |
| `android_integration_example.cpp` | JNI接口实现 |

### 示例文件 (Example Files) - 参考
| 文件 | 说明 |
|------|------|
| `MainActivity_Example.java` | Android Activity示例 |
| `AndroidManifest_Example.xml` | 清单文件示例 |
| `build_gradle_Example.txt` | Gradle配置示例 |
| `CMakeLists_Android.txt` | CMake配置示例 |

### 文档文件 (Documentation) - 参考
| 文件 | 说明 |
|------|------|
| `README_ANDROID_PORT.md` | 详细移植说明 |
| `PORTING_SUMMARY.md` | 移植工作总结 |
| `QUICK_START_GUIDE.md` | 本文件 |

## 🚀 集成步骤 (Integration Steps)

### 步骤 1: 准备Android项目

1. 创建新的Android项目（或使用现有项目）
2. 确保支持OpenGL ES 3.0
3. 下载ImGui源码

### 步骤 2: 复制文件

```bash
# 项目结构
YourAndroidProject/
├── app/
│   ├── src/
│   │   └── main/
│   │       ├── cpp/              # C++代码目录
│   │       │   ├── imgui/        # ImGui核心文件
│   │       │   │   ├── imgui.cpp
│   │       │   │   ├── imgui.h
│   │       │   │   ├── imgui_draw.cpp
│   │       │   │   ├── imgui_tables.cpp
│   │       │   │   ├── imgui_widgets.cpp
│   │       │   │   ├── imgui_internal.h
│   │       │   │   ├── stb_image.h
│   │       │   │   └── backends/
│   │       │   │       ├── imgui_impl_android.cpp
│   │       │   │       ├── imgui_impl_android.h
│   │       │   │       ├── imgui_impl_opengl3.cpp
│   │       │   │       └── imgui_impl_opengl3.h
│   │       │   ├── ui/           # 自定义UI文件
│   │       │   │   ├── ui_renderer.h
│   │       │   │   ├── ui_renderer.cpp
│   │       │   │   ├── imgui_custom_widgets.h
│   │       │   │   ├── imgui_custom_widgets.cpp
│   │       │   │   ├── globals.h
│   │       │   │   ├── bytearray.h
│   │       │   │   ├── main_android.cpp
│   │       │   │   └── android_integration_example.cpp
│   │       │   └── CMakeLists.txt
│   │       ├── java/             # Java代码目录
│   │       │   └── com/example/yourapp/
│   │       │       └── MainActivity.java
│   │       └── AndroidManifest.xml
│   └── build.gradle
```

### 步骤 3: 配置CMakeLists.txt

创建 `app/src/main/cpp/CMakeLists.txt`：

```cmake
cmake_minimum_required(VERSION 3.10.2)
project(imgui_android)

set(CMAKE_CXX_STANDARD 11)

# ImGui目录
set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/imgui)

# 包含目录
include_directories(
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
    ${CMAKE_CURRENT_SOURCE_DIR}/ui
)

# 源文件
add_library(imgui_android SHARED
    # ImGui核心
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    
    # ImGui后端
    ${IMGUI_DIR}/backends/imgui_impl_android.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
    
    # 自定义UI
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/ui_renderer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/imgui_custom_widgets.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/main_android.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/ui/android_integration_example.cpp
)

# 链接库
find_library(log-lib log)
find_library(android-lib android)
find_library(GLESv3-lib GLESv3)

target_link_libraries(imgui_android
    ${log-lib}
    ${android-lib}
    ${GLESv3-lib}
)

# 定义宏
target_compile_definitions(imgui_android PRIVATE
    IMGUI_IMPL_OPENGL_ES3
)
```

### 步骤 4: 配置build.gradle

在 `app/build.gradle` 中：

```gradle
android {
    compileSdk 33
    ndkVersion "25.1.8937393"
    
    defaultConfig {
        minSdk 21
        targetSdk 33
        
        externalNativeBuild {
            cmake {
                cppFlags "-std=c++11"
                arguments "-DANDROID_STL=c++_shared"
            }
        }
        
        ndk {
            abiFilters 'arm64-v8a', 'armeabi-v7a'
        }
    }
    
    externalNativeBuild {
        cmake {
            path file('src/main/cpp/CMakeLists.txt')
        }
    }
}
```

### 步骤 5: 配置AndroidManifest.xml

```xml
<manifest>
    <uses-feature
        android:glEsVersion="0x00030000"
        android:required="true" />
    
    <application
        android:hardwareAccelerated="true">
        <activity
            android:name=".MainActivity"
            android:screenOrientation="landscape">
        </activity>
    </application>
</manifest>
```

### 步骤 6: 创建MainActivity.java

参考 `MainActivity_Example.java`，关键代码：

```java
public class MainActivity extends Activity {
    static {
        System.loadLibrary("imgui_android");
    }
    
    private native boolean nativeInit(int width, int height, float dpiScale);
    private native void nativeRender();
    private native void nativeShutdown();
    private native void nativeToggleUI();
    
    // ... 实现OpenGL Surface和渲染器
}
```

### 步骤 7: 编译和运行

```bash
# 编译
./gradlew assembleDebug

# 安装到设备
adb install app/build/outputs/apk/debug/app-debug.apk

# 或直接运行
./gradlew installDebug
```

## 🎮 使用UI (Using the UI)

### 切换UI显示

```java
// 在Activity中
findViewById(R.id.toggle_button).setOnClickListener(v -> {
    nativeToggleUI();
});
```

### 处理触摸输入

触摸输入会自动通过ImGui Android后端处理，无需额外代码。

### 调整屏幕尺寸

```java
@Override
public void onSurfaceChanged(GL10 gl, int width, int height) {
    float dpiScale = getResources().getDisplayMetrics().density;
    nativeInit(width, height, dpiScale);
}
```

## ⚙️ 自定义配置 (Customization)

### 修改UI布局

编辑 `ui_renderer.cpp` 中的函数：
- `RageTab()` - 修改标签页内容
- `RenderTab()` - 修改标签布局
- `Decoration()` - 修改装饰元素

### 禁用粒子系统

在 `globals.h` 中：
```cpp
bool particles = false; // 设置为false禁用
```

### 更改主题颜色

在 `globals.h` 中：
```cpp
float accent_colour[4] = { 1.0f, 0.0f, 0.0f, 1.0f }; // 红色
```

## 🐛 常见问题 (Troubleshooting)

### 问题1: 编译错误 "undefined reference to glGenTextures"

**解决方案**: 确保链接了GLESv3库
```cmake
target_link_libraries(your_lib GLESv3)
```

### 问题2: UI不显示

**解决方案**: 
1. 检查`nativeInit()`是否成功返回
2. 确保OpenGL ES 3.0正确初始化
3. 调用`nativeToggleUI()`确保UI开启

### 问题3: 纹理不加载

**解决方案**:
1. 检查`bytearray.h`是否正确包含
2. 确保定义了`INCLUDE_BYTE_ARRAYS`宏
3. 检查OpenGL上下文是否正确创建

### 问题4: 触摸输入无响应

**解决方案**:
1. 确保GLSurfaceView正确接收触摸事件
2. 检查ImGui Android后端是否正确初始化
3. 确认UI是否可见（`toggled = true`）

### 问题5: 编译时内存不足

**解决方案**: bytearray.h文件很大，增加Gradle堆内存
```gradle
// gradle.properties
org.gradle.jvmargs=-Xmx4096m
```

## 📊 性能优化 (Performance)

### 1. 减少重绘
```cpp
// 使用RENDERMODE_WHEN_DIRTY而非CONTINUOUSLY
mGLSurfaceView.setRenderMode(GLSurfaceView.RENDERMODE_WHEN_DIRTY);
```

### 2. 禁用粒子系统（低端设备）
```cpp
particles = false;
```

### 3. 降低渲染分辨率
```java
// 使用较低的DPI scale
nativeInit(width, height, 0.75f);
```

### 4. 优化纹理大小
使用更小的纹理或压缩格式。

## 📱 测试设备要求

### 最低要求
- Android 5.0 (API 21)
- OpenGL ES 3.0支持
- 1GB RAM

### 推荐配置
- Android 8.0+ (API 26+)
- 2GB+ RAM
- 高DPI屏幕

## 📞 获取帮助

遇到问题？查看：
1. `README_ANDROID_PORT.md` - 详细技术文档
2. `PORTING_SUMMARY.md` - 移植工作详情
3. ImGui官方文档: https://github.com/ocornut/imgui
4. ImGui Android后端文档: `imgui/backends/imgui_impl_android.cpp`

## 📝 检查清单 (Checklist)

使用此清单确保正确集成：

- [ ] 复制所有必需文件到项目
- [ ] 配置CMakeLists.txt
- [ ] 配置build.gradle
- [ ] 配置AndroidManifest.xml（OpenGL ES 3.0）
- [ ] 创建MainActivity实现
- [ ] 加载native库
- [ ] 实现JNI方法声明
- [ ] 创建GLSurfaceView
- [ ] 设置OpenGL ES 3.0上下文
- [ ] 实现渲染器
- [ ] 调用nativeInit()
- [ ] 在渲染循环中调用nativeRender()
- [ ] 在onDestroy中调用nativeShutdown()
- [ ] 添加UI切换按钮
- [ ] 测试编译
- [ ] 测试运行
- [ ] 测试UI显示
- [ ] 测试触摸输入
- [ ] 测试屏幕旋转

全部完成？恭喜！您已成功集成Android UI！🎉
