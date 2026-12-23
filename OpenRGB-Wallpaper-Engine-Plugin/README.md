# OpenRGB Wallpaper Engine Sync C++ Plugin

This is a C++ plugin for **OpenRGB** that synchronizes your device lighting directly with the Wallpaper Engine companion application.

Unlike external scripts, this compiles into a native dynamic library (`.dll` on Windows or `.so` on Linux) and runs **directly inside the OpenRGB process**. It adds a custom "Wallpaper Device" settings tab to your OpenRGB user interface.

---

## 🛠️ Build and Compilation

Since OpenRGB plugins must match the Qt version and compiler architecture of the OpenRGB build you are running, you must compile the plugin from source.

### Prerequisites
* **CMake** (v3.16+)
* **Qt 5** or **Qt 6** Developer Libraries (matching your OpenRGB installation version)
* A C++ compiler supporting C++17 (MSVC on Windows, GCC/Clang on Linux)

### Compilation Steps

1. Open your terminal or developer command prompt in this directory:
   ```bash
   cd OpenRGB-Wallpaper-Engine-Plugin
   ```
2. Create and enter a build directory:
   ```bash
   mkdir build
   cd build
   ```
3. Generate the build configuration:
   * **For Qt6:**
     ```bash
     cmake -DCMAKE_PREFIX_PATH="C:/Qt/6.x/msvc2019_64" ..
     ```
   * **For Qt5:**
     ```bash
     cmake -DCMAKE_PREFIX_PATH="C:/Qt/5.15.x/msvc2019_64" ..
     ```
4. Build the plugin:
   ```bash
   cmake --build . --config Release
   ```

Upon completion, you will find `AnOpenRGBWallpaperPlugin.dll` (on Windows) or `AnOpenRGBWallpaperPlugin.so` (on Linux) in your build folder.

---

## 🚀 How to Install and Use

1. Copy the compiled library (`AnOpenRGBWallpaperPlugin.dll`/`.so`) into your local OpenRGB plugins directory:
   * **Windows:** `%APPDATA%/OpenRGB/plugins/`
   * **Linux:** `~/.config/OpenRGB/plugins/`
2. Start the **OpenRGB** application.
3. Open the **Settings** tab and go to **Plugins**. You should see the **OpenRGB Wallpaper Engine & Lively Wallpaper** plugin listed. Click **Enable**.
4. A new **Wallpaper Devices** sub-tab will appear in your settings.
5. In this tab, click **Add Device** once for each display running [RGB Wallpaper](https://github.com/qiangqiang101/RGB-Wallpaper):
   * Set the host and **UDP Port** to the port that display shows on screen (host `127.0.0.1`; the primary display uses `8133`, the others `8134`, `8135`, … from left to right). New devices get the next port automatically.
   * Configure Matrix settings (Aspect Ratio, Grid Density, Shapes, Blur) to match that display.
   * Set **Target FPS** to the frame rate the wallpaper should render at (default 60).
   * Click **Choose...** next to **Cover Image** to pick one of the built-in [cover images](../coverimages.md), or **Browse...** to use your own.
6. Click **Save Changes** to persist the configuration and start syncing colors in real time.
