/*----------------------------------------------------------*\
| OpenRGBWallpaperEnginePlugin.h                             |
|                                                            |
|   OpenRGB Wallpaper Plugin                                 |
|                                                            |
|   This file is part of the OpenRGB Wallpaper Plugin project|
|   SPDX-License-Identifier: GPL-2.0-or-later                |
\*----------------------------------------------------------*/

#pragma once

#define NOMINMAX
#include <QObject>
#include <QTimer>
#include <QSettings>
#include <QColor>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <map>
#include <vector>
#include <functional>
#include <memory>
#include <mutex>
#include "OpenRGBPluginInterface.h"

// Define platform-specific socket types
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#define SOCKET int
#define INVALID_SOCKET -1
#define closesocket close
#endif

// Configuration structure for a single wallpaper device.
// Instances are heap-allocated and never move: the controller's object_ptr
// points at them and OpenRGB calls back into them from device threads.
struct WallpaperDeviceConfig
{
    void*                   parent          = nullptr;
    RGBControllerInterface* controller      = nullptr;
    bool                    registered      = false;
    RGBController_Setup     setup{};
    QString                 name            = "New Display";
    QString                 host            = "127.0.0.1";
    int                     port            = 8133;
    QString                 size            = "16:9 Landscape";
    QString                 tier            = "Normal";
    int                     blur            = 20;
    int                     shape           = 0;
    int                     radius          = 2;
    int                     padding         = 0;
    QString                 bg_color        = "#000000";
    QString                 shutdown_color  = "#009bde";
    QString                 cover_image;
    int                     shutdown_effect = 0;
    bool                    show_fps        = false;
    int                     fps             = 60;
    int                     cover_stretch   = 2;
};

static const int WALLPAPER_FPS_MIN      = 1;
static const int WALLPAPER_FPS_MAX      = 60;
static const int WALLPAPER_FPS_DEFAULT  = 60;

// Cover image path/URL length is sent as one byte in the settings packet
static const int WALLPAPER_COVER_MAX_BYTES = 255;

class OpenRGBWallpaperEngineWidget;
class WallpaperRGBController;

class OpenRGBWallpaperEnginePlugin : public QObject, public OpenRGBPluginInterface
{
    Q_OBJECT
    Q_INTERFACES(OpenRGBPluginInterface)
    Q_PLUGIN_METADATA(IID "org.openrgb.OpenRGBPluginInterface" FILE "OpenRGBWallpaperEnginePlugin.json")
    
public:
    OpenRGBWallpaperEnginePlugin();
    virtual ~OpenRGBWallpaperEnginePlugin();

    // Required methods from OpenRGBPluginInterface
    virtual OpenRGBPluginInfo   GetPluginInfo() override;
    virtual unsigned int        GetPluginAPIVersion() override;

    virtual void                Load(OpenRGBPluginAPIInterface* plugin_api_ptr) override;
    virtual QWidget*            GetWidget() override;
    virtual QMenu*              GetTrayMenu() override;
    virtual void                Unload() override;

    // OpenRGBPluginInterface overrides for API Version 5
    virtual void                OnProfileAboutToLoad() override {}
    virtual void                OnProfileLoad(nlohmann::json profile_data) override {}
    virtual nlohmann::json      OnProfileSave() override { return nlohmann::json(); }
    virtual unsigned char*      OnSDKCommand(unsigned int pkt_id, unsigned char * pkt_data, unsigned int *pkt_size) override { return nullptr; }

    virtual void                ProfileManagerUpdated(unsigned int update_reason) override {}
    virtual void                ResourceManagerUpdated(unsigned int update_reason) override {}
    virtual void                SettingsManagerUpdated(unsigned int update_reason) override {}

    // Helper functions for settings and config
    void                        LoadConfig();
    void                        SaveConfig();
    void                        CreateController(WallpaperDeviceConfig& dev);
    void                        ApplyControllers();
    void                        AddDevice(std::unique_ptr<WallpaperDeviceConfig> dev);
    void                        RemoveDevice(int idx);

    void                        SendRGBData(const WallpaperDeviceConfig& dev);

private:
    OpenRGBPluginAPIInterface*  plugin_api;
    OpenRGBWallpaperEngineWidget* widget;
    
    // Native UDP socket
    SOCKET                      udp_socket;
    
    bool                        wsa_started;

    // Configured devices and virtual controllers
    std::vector<std::unique_ptr<WallpaperDeviceConfig>> devices;

    // Removed devices are kept alive until Unload, because OpenRGB, the GUI or
    // other plugins can still hold their controller pointer for a while.
    std::vector<std::unique_ptr<WallpaperDeviceConfig>> retired_devices;

    // Guards device config fields and last_settings_map: the UI thread writes
    // them, OpenRGB device threads read them in SendRGBData.
    std::mutex                  config_mutex;

    std::map<int, QByteArray>   last_settings_map;
    
    friend class OpenRGBWallpaperEngineWidget;
    
    void                        InitSocket();
    void                        CloseSocket();
    void                        SendDatagram(const QString& host, int port, const QByteArray& data);
    void                        BuildSetup(WallpaperDeviceConfig& dev);
    
    QByteArray                  CreateSettingsPacket(const WallpaperDeviceConfig& dev);
    std::vector<QByteArray>     CreateColorPackets(const std::vector<unsigned char>& rgb_data);
    std::vector<unsigned char>  InterpolateColors(const std::vector<unsigned char>& source_colors, int target_count);
};