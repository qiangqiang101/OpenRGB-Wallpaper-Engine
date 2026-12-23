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

[English README](README.md)

将你的壁纸变成一个 OpenRGB 设备。现在你可以通过 [OpenRGB](https://gitlab.com/CalcProgrammer1/OpenRGB) 控制壁纸上的 RGB 灯效，并将其与其它支持 OpenRGB 的设备同步。

<img width="904" height="711" alt="QQ_1783458311061" src="https://github.com/user-attachments/assets/b04a8d31-04e3-4a0a-ac78-678c364eedd2" />
<img width="904" height="711" alt="QQ_1783458318865" src="https://github.com/user-attachments/assets/a008beb0-08aa-4f8b-a4da-b28a5c00792c" />

# 📸 展示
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

# 🛠️ 下载
### 壁纸插件
## OpenRGB 0.9+ Pipeline/Next (插件 API 版本 5)
- [Windows 64](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux amd64](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux arm64](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux armhf](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux i386](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)

## OpenRGB 1.0 RC - 1.0 RC3 (插件 API 版本 4)
- [Windows 86](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Windows 64](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux amd64](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux arm64](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux armhf](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)
- [Linux i386](https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine/releases)

### 壁纸客户端
从 [GitHub](https://github.com/qiangqiang101/RGB-Wallpaper/releases) 或 [GitLab](https://gitlab.com/nollie/RGB-Wallpaper/-/releases) 下载 **RGB Wallpaper**（`RGB-Wallpaper-Setup-x.y.z.exe`）。一个安装程序即可为 Lively Wallpaper 和/或 Wallpaper Engine 安装，适用于所有显示器。Linux 安装包也在同一页面。详见 [RGB Wallpaper README](https://github.com/qiangqiang101/RGB-Wallpaper/blob/main/README.CN.md)。

## 封面图片
[封面图片](coverimages.md)

# 🖥️ 设置与多显示器
1. 安装插件（见[安装与使用指南](OpenRGB-Wallpaper-Engine-Plugin/README.CN.md#-安装与使用指南)）和 RGB Wallpaper，然后在 Lively Wallpaper 或 Wallpaper Engine 中将 **RGB Wallpaper** 应用到每个显示器。
2. 在收到灯光数据之前，每个显示器的屏幕中央会显示其端口：主显示器使用 **8133**，其他显示器从左到右依次为 **8134**、**8135**……
3. 在 OpenRGB 中打开插件的 **壁纸设备 (Wallpaper Devices)** 选项卡，为每个显示器点击一次 **Add Device**，将 **UDP Port** 设为该显示器的端口（主机 `127.0.0.1`），然后点击 **Save Changes**。新设备会自动使用下一个端口（8133、8134……）。
4. 收到灯光数据后端口提示会自动消失。

> **提示：** 如需不显示遮罩图片，请在 **Cover Image** 中填写 `none`。

# 🚧 前置需求
- [OpenRGB (by CalcProgrammer1)](https://gitlab.com/CalcProgrammer1/OpenRGB)
- [Lively Wallpaper](https://github.com/rocksdanister/lively/releases/latest)（推荐）或 [小红车](https://store.steampowered.com/app/431960/Wallpaper_Engine/)。新版小红车已不再支持应用程序壁纸，仅 `windows_7_support` 分支仍可使用（[切换方法](https://github.com/qiangqiang101/RGB-Wallpaper/blob/main/WPE.CN.md)）。Linux 上两者都不需要。
- [壁纸客户端 (GitHub)](https://github.com/qiangqiang101/RGB-Wallpaper/releases) 或 [壁纸客户端 (GitLab)](https://gitlab.com/nollie/RGB-Wallpaper/-/releases)，无需安装 .NET 运行时。

# 🔨 自行构建
1. 在当前目录下打开终端或开发者命令提示符：
   ```bash
   cd OpenRGB-Wallpaper-Engine-Plugin
   ```
2. 创建并进入构建目录：
   ```bash
   mkdir build
   cd build
   ```
3. 生成构建配置：
   * **Qt6 版本:**
     ```bash
     cmake -DCMAKE_PREFIX_PATH="C:/Qt/6.x/msvc2019_64" ..
     ```
   * **Qt5 版本:**
     ```bash
     cmake -DCMAKE_PREFIX_PATH="C:/Qt/5.15.x/msvc2019_64" ..
     ```
4. 构建插件：
   ```bash
   cmake --build . --config Release
   ```

构建完成后，你将在 `build` 文件夹中找到 `AnOpenRGBWallpaperPlugin.dll`（Windows）或 `AnOpenRGBWallpaperPlugin.so`（Linux）。

# 🚀 相关项目
- [RGB Wallpaper](https://github.com/qiangqiang101/RGB-Wallpaper/blob/main/README.CN.md)：壁纸客户端
- [SignalRGB Wallpaper Engine](https://github.com/qiangqiang101/SignalRGB-Wallpaper-Engine/blob/main/README.CN.md)
