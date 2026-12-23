# OpenRGB Wallpaper Engine 2
![Github All Releases](https://img.shields.io/github/downloads/qiangqiang101/OpenRGB-Wallpaper-Engine/total.svg)
![GitHub release (latest by date)](https://img.shields.io/github/v/release/qiangqiang101/OpenRGB-Wallpaper-Engine)
![GitHub](https://img.shields.io/github/license/qiangqiang101/OpenRGB-Wallpaper-Engine)
![GitHub branch checks state](https://img.shields.io/github/checks-status/qiangqiang101/OpenRGB-Wallpaper-Engine/main)
![GitHub issues](https://img.shields.io/github/issues/qiangqiang101/OpenRGB-Wallpaper-Engine)
![GitHub forks](https://img.shields.io/github/forks/qiangqiang101/OpenRGB-Wallpaper-Engine?style=social)
![GitHub Repo stars](https://img.shields.io/github/stars/qiangqiang101/OpenRGB-Wallpaper-Engine?style=social)
![YouTube Channel Subscribers](https://img.shields.io/youtube/channel/subscribers/UCAZlasvEy1euunP1M7nwj5Q?style=social)
[![Donate via PayPal](https://img.shields.io/badge/Donate-Paypal-brightgreen)](https://paypal.me/imnotmental)
[![Follow on Patreon](https://img.shields.io/badge/Donate-Patreon-orange)](https://www.patreon.com/imnotmental)

[中文 README](README.CN.md)

Turn your wallpaper into an OpenRGB device. You can now control the RGB lighting on your wallpaper and synchronize wallpaper with other OpenRGB compatible devices by [OpenRGB](https://gitlab.com/CalcProgrammer1/OpenRGB).

<img width="904" height="711" alt="QQ_1783458311061" src="https://github.com/user-attachments/assets/b04a8d31-04e3-4a0a-ac78-678c364eedd2" />
<img width="904" height="711" alt="QQ_1783458318865" src="https://github.com/user-attachments/assets/a008beb0-08aa-4f8b-a4da-b28a5c00792c" />

# 📸 Showcase
<table>
   <tr>
      <td><img src="https://user-images.githubusercontent.com/11488961/202174752-3ecf4780-be04-40de-9382-d5ad14732104.JPG" /></td>
      <td><img src="https://user-images.githubusercontent.com/11488961/202174762-a31ea030-35ec-47d6-a1b7-d8cee2229893.JPG" /></td>
   </tr>
   <tr>
      <td><img src="https://user-images.githubusercontent.com/11488961/202174765-5b2bbdfc-581e-4bf2-ab65-979c0533dd4b.JPG" /></td>
      <td><img src="https://user-images.githubusercontent.com/11488961/202174769-6164a88d-039d-4922-a501-51649a4a2da6.JPG" /></td>
   </tr>
</table>

# 🛠️ Download
### Wallpaper Plugin
## OpenRGB 0.9+ Pipeline/Next (Plugin API Version 5)
- [Windows 64](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux amd64](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux arm64](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux armhf](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux i386](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)

## OpenRGB 1.0 RC - 1.0 RC3 (Plugin API Version 4)
- [Windows 86](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Windows 64](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux amd64](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux arm64](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux armhf](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux i386](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)

### Wallpaper Client
Download **RGB Wallpaper** (`RGB-Wallpaper-Setup-x.y.z.exe`) from [GitHub](https://github.com/qiangqiang101/RGB-Wallpaper/releases) or [GitLab](https://gitlab.com/nollie/RGB-Wallpaper/-/releases). One installer sets it up for Lively Wallpaper and/or Wallpaper Engine, for all your displays. Linux packages are on the same page. See the [RGB Wallpaper README](https://github.com/qiangqiang101/RGB-Wallpaper) for details.

## Cover Images
[Cover Images](coverimages.md)

# 🖥️ Setup & Multiple Displays
1. Install the plugin (see [How to Install and Use](OpenRGB-Wallpaper-Engine-Plugin/README.md#-how-to-install-and-use)) and RGB Wallpaper, then apply **RGB Wallpaper** to each display in Lively Wallpaper or Wallpaper Engine.
2. Each display shows its port in the middle of the screen until it receives lighting: the primary display uses **8133**, the others **8134**, **8135**, … from left to right.
3. In OpenRGB, open the plugin's **Wallpaper Devices** tab, click **Add Device** once per display, set **UDP Port** to that display's port (host `127.0.0.1`), and click **Save Changes**. New devices get the next port automatically (8133, 8134, …).
4. The port label disappears as soon as lighting arrives.

> **Tip:** to show the LEDs without a cover image, enter `none` in the **Cover Image** field.

# 🚧 Prerequisite
- [OpenRGB by CalcProgrammer1](https://gitlab.com/CalcProgrammer1/OpenRGB)
- [Lively Wallpaper](https://github.com/rocksdanister/lively/releases/latest) (recommended) or [Wallpaper Engine](https://store.steampowered.com/app/431960/Wallpaper_Engine/). Current Wallpaper Engine versions no longer run Application wallpapers; only its `windows_7_support` branch does ([how to switch](https://github.com/qiangqiang101/RGB-Wallpaper/blob/main/WPE.md)). On Linux neither is needed.
- [Wallpaper Client (GitHub)](https://github.com/qiangqiang101/RGB-Wallpaper/releases) or [Wallpaper Client (GitLab)](https://gitlab.com/nollie/RGB-Wallpaper/-/releases). No .NET runtime is needed.

# 🔨 Build yourself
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

# 🚀 Related Projects
- [RGB Wallpaper](https://github.com/qiangqiang101/RGB-Wallpaper): the wallpaper client
- [SignalRGB Wallpaper Engine](https://github.com/qiangqiang101/SignalRGB-Wallpaper-Engine)
