/*----------------------------------------------------------*\
| OpenRGBWallpaperEnginePlugin.cpp                           |
|                                                            |
|   OpenRGB Wallpaper Plugin                                 |
|                                                            |
|   This file is part of the OpenRGB Wallpaper Plugin project|
|   SPDX-License-Identifier: GPL-2.0-or-later                |
\*----------------------------------------------------------*/

#include "OpenRGBWallpaperEnginePlugin.h"
#include "OpenRGBWallpaperEngineWidget.h"
#include <cmath>
#include <algorithm>
#include <cstring>
#include <QFile>
#include <QDir>
#include <QFileInfo>

static QString GetSettingsFilePath()
{
    QString appdata = qgetenv("APPDATA");
    if (appdata.isEmpty())
    {
        appdata = QDir::homePath() + "/AppData/Roaming";
    }
    return appdata + "/OpenRGB/plugins/settings/wallpaper.json";
}

static const int MAX_LEDS_IN_PACKET = 480;

// Matrix Sizes mapping helper (exactly same as wallpaper2.js)
static const std::map<QString, int> MATRIX_SIZE_MAP = {
    {"4:3 Landscape", 0}, {"4:3 Portrait", 1}, {"5:4 Landscape", 2}, {"5:4 Portrait", 3},
    {"16:9 Landscape", 4}, {"16:9 Portrait", 5}, {"16:10 Landscape", 6}, {"16:10 Portrait", 7},
    {"21:9 Landscape", 8}, {"21:9 Portrait", 9}, {"32:9 Landscape", 10}, {"32:9 Portrait", 11},
    {"4:1 Landscape", 12}, {"4:1 Portrait", 13}
};

static const std::map<QString, int> MATRIX_TIER_MAP = {
    {"Small", 0}, {"Normal", 1}, {"Large", 2}, {"X Large", 3}
};

struct SizeGrid {
    int w;
    int h;
};

static SizeGrid GetGridSize(const QString& size_str, const QString& tier_str) {
    int w = 48, h = 27; // Default 16:9 Normal
    
    if (size_str == "16:9 Landscape") {
        if (tier_str == "Small") { w = 32; h = 18; }
        else if (tier_str == "Normal") { w = 48; h = 27; }
        else if (tier_str == "Large") { w = 64; h = 36; }
        else if (tier_str == "X Large") { w = 128; h = 72; }
    }
    else if (size_str == "16:9 Portrait") {
        if (tier_str == "Small") { w = 18; h = 32; }
        else if (tier_str == "Normal") { w = 27; h = 48; }
        else if (tier_str == "Large") { w = 36; h = 64; }
        else if (tier_str == "X Large") { w = 72; h = 128; }
    }
    else if (size_str == "4:3 Landscape") {
        if (tier_str == "Small") { w = 8; h = 6; }
        else if (tier_str == "Normal") { w = 16; h = 12; }
        else if (tier_str == "Large") { w = 32; h = 24; }
        else if (tier_str == "X Large") { w = 64; h = 48; }
    }
    else if (size_str == "4:3 Portrait") {
        if (tier_str == "Small") { w = 6; h = 8; }
        else if (tier_str == "Normal") { w = 12; h = 16; }
        else if (tier_str == "Large") { w = 24; h = 32; }
        else if (tier_str == "X Large") { w = 48; h = 64; }
    }
    else if (size_str == "5:4 Landscape") {
        if (tier_str == "Small") { w = 10; h = 8; }
        else if (tier_str == "Normal") { w = 20; h = 16; }
        else if (tier_str == "Large") { w = 40; h = 32; }
        else if (tier_str == "X Large") { w = 80; h = 64; }
    }
    else if (size_str == "5:4 Portrait") {
        if (tier_str == "Small") { w = 8; h = 10; }
        else if (tier_str == "Normal") { w = 16; h = 20; }
        else if (tier_str == "Large") { w = 32; h = 40; }
        else if (tier_str == "X Large") { w = 64; h = 80; }
    }
    else if (size_str == "16:10 Landscape") {
        if (tier_str == "Small") { w = 32; h = 20; }
        else if (tier_str == "Normal") { w = 48; h = 30; }
        else if (tier_str == "Large") { w = 64; h = 40; }
        else if (tier_str == "X Large") { w = 128; h = 80; }
    }
    else if (size_str == "16:10 Portrait") {
        if (tier_str == "Small") { w = 20; h = 32; }
        else if (tier_str == "Normal") { w = 30; h = 48; }
        else if (tier_str == "Large") { w = 40; h = 64; }
        else if (tier_str == "X Large") { w = 80; h = 128; }
    }
    else if (size_str == "21:9 Landscape") {
        if (tier_str == "Small") { w = 42; h = 18; }
        else if (tier_str == "Normal") { w = 63; h = 27; }
        else if (tier_str == "Large") { w = 84; h = 36; }
        else if (tier_str == "X Large") { w = 168; h = 72; }
    }
    else if (size_str == "21:9 Portrait") {
        if (tier_str == "Small") { w = 18; h = 42; }
        else if (tier_str == "Normal") { w = 27; h = 63; }
        else if (tier_str == "Large") { w = 36; h = 84; }
        else if (tier_str == "X Large") { w = 72; h = 168; }
    }
    else if (size_str == "32:9 Landscape") {
        if (tier_str == "Small") { w = 64; h = 18; }
        else if (tier_str == "Normal") { w = 96; h = 27; }
        else if (tier_str == "Large") { w = 128; h = 36; }
        else if (tier_str == "X Large") { w = 256; h = 72; }
    }
    else if (size_str == "32:9 Portrait") {
        if (tier_str == "Small") { w = 18; h = 64; }
        else if (tier_str == "Normal") { w = 27; h = 96; }
        else if (tier_str == "Large") { w = 36; h = 128; }
        else if (tier_str == "X Large") { w = 72; h = 256; }
    }
    else if (size_str == "4:1 Landscape") {
        if (tier_str == "Small") { w = 8; h = 2; }
        else if (tier_str == "Normal") { w = 16; h = 4; }
        else if (tier_str == "Large") { w = 32; h = 8; }
        else if (tier_str == "X Large") { w = 64; h = 16; }
    }
    else if (size_str == "4:1 Portrait") {
        if (tier_str == "Small") { w = 2; h = 8; }
        else if (tier_str == "Normal") { w = 4; h = 16; }
        else if (tier_str == "Large") { w = 8; h = 32; }
        else if (tier_str == "X Large") { w = 16; h = 64; }
    }
    
    return {w, h};
}

static void DeviceUpdateLEDs(void* obj_ptr)
{
    WallpaperDeviceConfig*          dev_ptr     = (WallpaperDeviceConfig*)obj_ptr;
    OpenRGBWallpaperEnginePlugin*   this_ptr    = (OpenRGBWallpaperEnginePlugin*)dev_ptr->parent;

    if (this_ptr)
    {
        this_ptr->SendRGBData(*dev_ptr);
    }
}

static void ReadDeviceFromJson(WallpaperDeviceConfig& dev, const QJsonObject& obj)
{
    WallpaperDeviceConfig def;
    dev.name            = obj["name"].toString(def.name);
    dev.host            = obj["host"].toString(def.host);
    dev.port            = obj["port"].toInt(def.port);
    dev.size            = obj["size"].toString(def.size);
    dev.tier            = obj["tier"].toString(def.tier);
    dev.blur            = obj["blur"].toInt(def.blur);
    dev.shape           = obj["shape"].toInt(def.shape);
    dev.radius          = obj["radius"].toInt(def.radius);
    dev.padding         = obj["padding"].toInt(def.padding);
    dev.bg_color        = obj["bg_color"].toString(def.bg_color);
    dev.shutdown_color  = obj["shutdown_color"].toString(def.shutdown_color);
    dev.cover_image     = obj["cover_image"].toString();
    dev.shutdown_effect = obj["shutdown_effect"].toInt(def.shutdown_effect);
    dev.show_fps        = obj["show_fps"].toBool(def.show_fps);
    dev.fps             = std::clamp(obj["fps"].toInt(WALLPAPER_FPS_DEFAULT), WALLPAPER_FPS_MIN, WALLPAPER_FPS_MAX);
    dev.cover_stretch   = obj["cover_stretch"].toInt(def.cover_stretch);
}

OpenRGBWallpaperEnginePlugin::OpenRGBWallpaperEnginePlugin()
{
    plugin_api  = nullptr;
    widget      = nullptr;
    udp_socket  = INVALID_SOCKET;
    wsa_started = false;
}

OpenRGBWallpaperEnginePlugin::~OpenRGBWallpaperEnginePlugin()
{
    Unload();
}

OpenRGBPluginInfo OpenRGBWallpaperEnginePlugin::GetPluginInfo()
{
    OpenRGBPluginInfo info;
    info.Name        = "OpenRGB Wallpaper Engine & Lively Wallpaper Plugin";
    info.Description = "Turn your wallpaper into an OpenRGB device. You can now control the RGB lighting on your wallpaper and synchronize wallpaper with other OpenRGB compatible devices by OpenRGB.";
    info.Version     = "2.3.0";
    info.Commit      = "master";
    info.URL         = "https://github.com/qiangqiang101/OpenRGB-Wallpaper-Engine";
    info.Location    = OPENRGB_PLUGIN_LOCATION_SETTINGS;
    info.Label       = "Wallpaper Devices";
	info.Icon.load(":/OpenRGBWallpaperEnginePlugin.png");
    return info;
}

unsigned int OpenRGBWallpaperEnginePlugin::GetPluginAPIVersion()
{
    return OPENRGB_PLUGIN_API_VERSION;
}

void OpenRGBWallpaperEnginePlugin::BuildSetup(WallpaperDeviceConfig& dev)
{
    dev.setup                                               = RGBController_Setup{};
    dev.setup.object_ptr                                    = (void *)&dev;

    dev.setup.name                                          = dev.name.toStdString();
    dev.setup.vendor                                        = "SignalRGB-WPE";
    dev.setup.description                                   = "Virtual Wallpaper Engine Device";
    // Device identity: the Effects plugin and OpenRGB profiles match saved
    // devices on name, vendor, description, version, serial and location, so
    // keep this fixed across plugin releases
    dev.setup.version                                       = "2.0.0";
    dev.setup.type                                          = DEVICE_TYPE_MONITOR; // Monitor icon in the Devices tab; also part of profile matching, keep fixed
    dev.setup.flags                                         = 0;

    // Add Direct Mode
    mode direct_mode;
    direct_mode.name                                        = "Direct";
    direct_mode.value                                       = 0;
    direct_mode.flags                                       = MODE_FLAG_HAS_PER_LED_COLOR;
    direct_mode.color_mode                                  = MODE_COLORS_PER_LED;
    dev.setup.modes.push_back(direct_mode);
    dev.setup.active_mode                                   = 0;

    SizeGrid grid                                           = GetGridSize(dev.size, dev.tier);

    zone wpe_zone;
    wpe_zone.name                                           = "Wallpaper Matrix";
    wpe_zone.type                                           = ZONE_TYPE_MATRIX;
    wpe_zone.leds_count                                     = grid.w * grid.h;
    wpe_zone.leds_min                                       = wpe_zone.leds_count;
    wpe_zone.leds_max                                       = wpe_zone.leds_count;
    wpe_zone.start_idx                                      = 0;

    wpe_zone.matrix_map.Set(grid.h, grid.w, nullptr);

    for (int y = 0; y < grid.h; ++y)
    {
        for (int x = 0; x < grid.w; ++x)
        {
            wpe_zone.matrix_map.map[y * grid.w + x] = y * grid.w + x;
        }
    }

    dev.setup.zones.push_back(wpe_zone);

    for (int i = 0; i < grid.w * grid.h; ++i)
    {
        led new_led;
        new_led.name                                        = "LED " + std::to_string(i + 1);
        new_led.value                                       = i;
        dev.setup.leds.push_back(new_led);
    }

    dev.setup.DeviceConfigureZone                           = nullptr;
    dev.setup.DeviceUpdateLEDs                              = DeviceUpdateLEDs;
    dev.setup.DeviceUpdateZoneLEDs                          = nullptr;
    dev.setup.DeviceUpdateSingleLED                         = nullptr;
    dev.setup.DeviceUpdateMode                              = nullptr;
    dev.setup.DeviceSaveMode                                = nullptr;
    dev.setup.DeviceUpdateZoneMode                          = nullptr;
    dev.setup.DeviceUpdateDeviceSpecificConfiguration       = nullptr;
    dev.setup.DeviceUpdateDeviceSpecificZoneConfiguration   = nullptr;
}

void OpenRGBWallpaperEnginePlugin::CreateController(WallpaperDeviceConfig& dev)
{
    dev.parent      = this;
    BuildSetup(dev);
    dev.controller  = plugin_api->CreateVirtualRGBController(&dev.setup);
}

void OpenRGBWallpaperEnginePlugin::Load(OpenRGBPluginAPIInterface* plugin_api_ptr)
{
    plugin_api = plugin_api_ptr;

    LoadConfig();
    InitSocket();

    // Register controllers
    for (auto& dev : devices)
    {
        CreateController(*dev);
        plugin_api->RegisterVirtualRGBController(dev->controller);
        dev->registered = true;

        // Push initial/black frame to trigger connection
        SendRGBData(*dev);
    }
}

void OpenRGBWallpaperEnginePlugin::Unload()
{
    if (widget)
    {
        delete widget;
        widget = nullptr;
    }

    // Unregister and delete virtual controllers. Unload can run twice (OpenRGB
    // calls it, then the destructor does), so everything is cleared afterwards.
    if (plugin_api)
    {
        for (auto* list : { &devices, &retired_devices })
        {
            for (auto& dev : *list)
            {
                if (dev->controller)
                {
                    plugin_api->UnregisterVirtualRGBController(dev->controller);
                    plugin_api->DeleteVirtualRGBController(dev->controller);
                    dev->controller = nullptr;
                    dev->registered = false;
                }
            }
        }
    }

    devices.clear();
    retired_devices.clear();
    last_settings_map.clear();
    plugin_api = nullptr;

    CloseSocket();
}

QWidget* OpenRGBWallpaperEnginePlugin::GetWidget()
{
    if (!widget)
    {
        widget = new OpenRGBWallpaperEngineWidget(this);
    }
    widget->RefreshDevicesList();
    return widget;
}

QMenu* OpenRGBWallpaperEnginePlugin::GetTrayMenu()
{
    return nullptr;
}

void OpenRGBWallpaperEnginePlugin::LoadConfig()
{
    devices.clear();
    QString path = GetSettingsFilePath();
    QFile file(path);
    if (file.exists() && file.open(QIODevice::ReadOnly))
    {
        QByteArray data = file.readAll();
        file.close();

        QJsonArray arr = QJsonDocument::fromJson(data).array();
        for (int i = 0; i < arr.size(); ++i)
        {
            auto dev = std::make_unique<WallpaperDeviceConfig>();
            dev->parent = this;
            ReadDeviceFromJson(*dev, arr[i].toObject());
            devices.push_back(std::move(dev));
        }
    }

    if (devices.empty())
    {
        // Add a default device
        auto def = std::make_unique<WallpaperDeviceConfig>();
        def->parent = this;
        def->name   = "Primary Display";
        devices.push_back(std::move(def));
    }
}

void OpenRGBWallpaperEnginePlugin::SaveConfig()
{
    QString path = GetSettingsFilePath();
    QFileInfo file_info(path);
    QDir dir = file_info.dir();
    if (!dir.exists())
    {
        dir.mkpath(".");
    }

    QJsonArray arr;
    {
        std::lock_guard<std::mutex> lock(config_mutex);
        for (const auto& dev : devices)
        {
            QJsonObject obj;
            obj["name"]             = dev->name;
            obj["host"]             = dev->host;
            obj["port"]             = dev->port;
            obj["size"]             = dev->size;
            obj["tier"]             = dev->tier;
            obj["blur"]             = dev->blur;
            obj["shape"]            = dev->shape;
            obj["radius"]           = dev->radius;
            obj["padding"]          = dev->padding;
            obj["bg_color"]         = dev->bg_color;
            obj["shutdown_color"]   = dev->shutdown_color;
            obj["cover_image"]      = dev->cover_image;
            obj["shutdown_effect"]  = dev->shutdown_effect;
            obj["show_fps"]         = dev->show_fps;
            obj["fps"]              = dev->fps;
            obj["cover_stretch"]    = dev->cover_stretch;
            arr.append(obj);
        }
    }

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly))
    {
        return;
    }
    file.write(QJsonDocument(arr).toJson(QJsonDocument::Indented));
    file.close();
}

void OpenRGBWallpaperEnginePlugin::AddDevice(std::unique_ptr<WallpaperDeviceConfig> dev)
{
    dev->parent = this;
    std::lock_guard<std::mutex> lock(config_mutex);
    devices.push_back(std::move(dev));
}

void OpenRGBWallpaperEnginePlugin::RemoveDevice(int idx)
{
    std::lock_guard<std::mutex> lock(config_mutex);
    if (idx < 0 || idx >= (int)devices.size()) return;

    // Its controller stays registered until Save Changes, and the config object
    // stays alive until Unload, so pending callbacks never hit freed memory.
    if (devices[idx]->controller)
    {
        retired_devices.push_back(std::move(devices[idx]));
    }
    devices.erase(devices.begin() + idx);
}

void OpenRGBWallpaperEnginePlugin::ApplyControllers()
{
    if (!plugin_api) return;

    // Unregister controllers of removed devices. They are not deleted here:
    // OpenRGB's GUI and other plugins drop their pointers asynchronously.
    for (auto& dev : retired_devices)
    {
        if (dev->controller && dev->registered)
        {
            plugin_api->UnregisterVirtualRGBControllerInThread(dev->controller);
            dev->registered = false;
        }
    }

    {
        std::lock_guard<std::mutex> lock(config_mutex);
        last_settings_map.clear();
    }

    for (auto& dev : devices)
    {
        if (dev->controller)
        {
            // Reconfigure in place, so every existing reference stays valid
            BuildSetup(*dev);
            plugin_api->UpdateVirtualRGBController(dev->controller, &dev->setup);
        }
        else
        {
            CreateController(*dev);
        }

        if (!dev->registered)
        {
            plugin_api->RegisterVirtualRGBControllerInThread(dev->controller);
            dev->registered = true;
        }

        SendRGBData(*dev);
    }
}

void OpenRGBWallpaperEnginePlugin::InitSocket()
{
#ifdef _WIN32
    WSADATA wsaData;
    wsa_started = (WSAStartup(MAKEWORD(2, 2), &wsaData) == 0);
#endif
    udp_socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
}

void OpenRGBWallpaperEnginePlugin::CloseSocket()
{
    if (udp_socket != INVALID_SOCKET)
    {
        closesocket(udp_socket);
        udp_socket = INVALID_SOCKET;
    }
#ifdef _WIN32
    if (wsa_started)
    {
        WSACleanup();
        wsa_started = false;
    }
#endif
}

void OpenRGBWallpaperEnginePlugin::SendDatagram(const QString& host, int port, const QByteArray& data)
{
    if (udp_socket == INVALID_SOCKET || host.isEmpty()) return;

    sockaddr_in dest;
    std::memset(&dest, 0, sizeof(dest));
    dest.sin_family = AF_INET;
    dest.sin_port = htons(port);

    if (inet_pton(AF_INET, host.toStdString().c_str(), &dest.sin_addr) != 1) return;

    sendto(udp_socket, data.constData(), data.size(), 0, (struct sockaddr*)&dest, sizeof(dest));
}

void OpenRGBWallpaperEnginePlugin::SendRGBData(const WallpaperDeviceConfig& dev)
{
    if (udp_socket == INVALID_SOCKET) return;

    // Snapshot the config under the lock; this runs on OpenRGB device threads
    // while the UI thread may be editing the same device.
    QString                 host;
    int                     port;
    int                     target_leds;
    RGBControllerInterface* controller;
    QByteArray              settings_pkt;
    bool                    send_settings = false;
    {
        std::lock_guard<std::mutex> lock(config_mutex);
        host        = dev.host;
        port        = dev.port;
        controller  = dev.controller;

        SizeGrid grid = GetGridSize(dev.size, dev.tier);
        target_leds = grid.w * grid.h;

        // Send Settings packet if config changed
        settings_pkt = CreateSettingsPacket(dev);
        if (last_settings_map[port] != settings_pkt)
        {
            last_settings_map[port] = settings_pkt;
            send_settings = true;
        }
    }

    if (send_settings)
    {
        SendDatagram(host, port, settings_pkt);
    }

    // Convert current RGBColor buffer to R, G, B bytes
    std::vector<unsigned char> source_colors;
    if (controller)
    {
        unsigned int led_count = controller->GetLEDCount();
        source_colors.reserve(led_count * 3);
        for (unsigned int color_idx = 0; color_idx < led_count; color_idx++)
        {
            RGBColor color = controller->GetColor(color_idx);
            source_colors.push_back(RGBGetRValue(color));
            source_colors.push_back(RGBGetGValue(color));
            source_colors.push_back(RGBGetBValue(color));
        }
    }

    // Interpolate the colors to fit the grid matrix
    std::vector<unsigned char> interpolated = InterpolateColors(source_colors, target_leds);

    // Create and stream color packets
    std::vector<QByteArray> pkts = CreateColorPackets(interpolated);
    for (const QByteArray& pkt : pkts)
    {
        SendDatagram(host, port, pkt);
    }
}

QByteArray OpenRGBWallpaperEnginePlugin::CreateSettingsPacket(const WallpaperDeviceConfig& dev)
{
    QByteArray packet;
    packet.append((char)0x01); // SettingPacketHeader = 0x01
    
    int size_idx = 4;
    auto size_it = MATRIX_SIZE_MAP.find(dev.size);
    if (size_it != MATRIX_SIZE_MAP.end()) size_idx = size_it->second;
    
    int tier_idx = 1;
    auto tier_it = MATRIX_TIER_MAP.find(dev.tier);
    if (tier_it != MATRIX_TIER_MAP.end()) tier_idx = tier_it->second;
    
    packet.append((char)size_idx);
    packet.append((char)tier_idx);
    packet.append((char)dev.shutdown_effect);
    packet.append((char)(dev.show_fps ? 1 : 0));
    packet.append((char)dev.blur);
    packet.append((char)dev.shape);
    packet.append((char)dev.radius);
    packet.append((char)dev.padding);
    packet.append((char)std::clamp(dev.fps, WALLPAPER_FPS_MIN, WALLPAPER_FPS_MAX)); // Target FPS
    packet.append((char)dev.cover_stretch);
    packet.append((char)0);  // CpuUsagePauseValue = 0
    
    // Background Color
    QColor bg(dev.bg_color);
    if (!bg.isValid()) bg = QColor(0, 0, 0);
    packet.append((char)bg.red());
    packet.append((char)bg.green());
    packet.append((char)bg.blue());
    
    // Shutdown Color
    QColor sd(dev.shutdown_color);
    if (!sd.isValid()) sd = QColor(0, 155, 222);
    packet.append((char)sd.red());
    packet.append((char)sd.green());
    packet.append((char)sd.blue());
    
    // Cover Image URL Length Prefix & Bytes
    QString cover_url = dev.cover_image;
    if (cover_url.isEmpty())
    {
        cover_url = "https://github.com/qiangqiang101/OpenRGB-Wallpaper/raw/master/Wallpaper-Wallpaper/razer5.png?raw=true";
    }
    
    QByteArray cover_bytes = cover_url.toUtf8();
    packet.append((char)cover_bytes.length());
    packet.append(cover_bytes);
    
    return packet;
}

std::vector<QByteArray> OpenRGBWallpaperEnginePlugin::CreateColorPackets(const std::vector<unsigned char>& rgb_data)
{
    int led_count = rgb_data.size() / 3;
    int num_packets = (int)std::ceil((double)led_count / MAX_LEDS_IN_PACKET);
    std::vector<QByteArray> packets;
    
    for (int curr_packet = 0; curr_packet < num_packets; ++curr_packet)
    {
        QByteArray packet;
        packet.append((char)0x00); // ColorPacketHeader = 0x00
        packet.append((char)curr_packet);
        packet.append((char)num_packets);
        
        int start = curr_packet * MAX_LEDS_IN_PACKET * 3;
        int end = std::min((curr_packet + 1) * MAX_LEDS_IN_PACKET * 3, (int)rgb_data.size());
        
        packet.append((const char*)&rgb_data[start], end - start);
        packets.push_back(packet);
    }
    return packets;
}

std::vector<unsigned char> OpenRGBWallpaperEnginePlugin::InterpolateColors(const std::vector<unsigned char>& source_colors, int target_count)
{
    if (target_count <= 1)
    {
        std::vector<unsigned char> output(target_count * 3, 0);
        if (!source_colors.empty() && target_count == 1)
        {
            output[0] = source_colors[0];
            output[1] = source_colors[1];
            output[2] = source_colors[2];
        }
        return output;
    }

    if (source_colors.empty())
    {
        return std::vector<unsigned char>(target_count * 3, 0);
    }
    
    int num_source = source_colors.size() / 3;
    std::vector<unsigned char> output(target_count * 3, 0);
    
    if (num_source == 1)
    {
        unsigned char r = source_colors[0];
        unsigned char g = source_colors[1];
        unsigned char b = source_colors[2];
        for (int j = 0; j < target_count; ++j)
        {
            output[j * 3] = r;
            output[j * 3 + 1] = g;
            output[j * 3 + 2] = b;
        }
        return output;
    }
    
    for (int j = 0; j < target_count; ++j)
    {
        double idx = (double)j * (num_source - 1) / (target_count - 1);
        int idx_low = (int)std::floor(idx);
        int idx_high = std::min(idx_low + 1, num_source - 1);
        double weight = idx - idx_low;
        
        int src_low_idx = idx_low * 3;
        int src_high_idx = idx_high * 3;
        
        unsigned char r_low = source_colors[src_low_idx];
        unsigned char g_low = source_colors[src_low_idx + 1];
        unsigned char b_low = source_colors[src_low_idx + 2];
        
        unsigned char r_high = source_colors[src_high_idx];
        unsigned char g_high = source_colors[src_high_idx + 1];
        unsigned char b_high = source_colors[src_high_idx + 2];
        
        output[j * 3]     = (unsigned char)(r_low + (r_high - r_low) * weight);
        output[j * 3 + 1] = (unsigned char)(g_low + (g_high - g_low) * weight);
        output[j * 3 + 2] = (unsigned char)(b_low + (b_high - b_low) * weight);
    }
    
    return output;
}