#include "OpenRGBWallpaperEngineWidget.h"
#include "OpenRGBWallpaperEnginePlugin.h"
#include "ui_OpenRGBWallpaperEngineWidget.h"
#include "CoverImagePickerDialog.h"
#include <QColorDialog>
#include <QFileDialog>
#include <QMessageBox>

OpenRGBWallpaperEngineWidget::OpenRGBWallpaperEngineWidget(OpenRGBWallpaperEnginePlugin* plugin_ptr, QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::OpenRGBWallpaperEngineWidget)
    , plugin(plugin_ptr)
    , current_device_idx(-1)
    , updating_ui(false)
{
    ui->setupUi(this);
    
    // Populate dropdown items
    ui->size_combo->addItems({
        "4:3 Landscape", "4:3 Portrait", "5:4 Landscape", "5:4 Portrait",
        "16:9 Landscape", "16:9 Portrait", "16:10 Landscape", "16:10 Portrait",
        "21:9 Landscape", "21:9 Portrait", "32:9 Landscape", "32:9 Portrait",
        "4:1 Landscape", "4:1 Portrait"
    });
    
    ui->tier_combo->addItems({"Small", "Normal", "Large", "X Large"});
    
    ui->shape_combo->addItems({"Rectangle", "Circle", "Rounded Rectangle"});
    
    ui->shutdown_combo->addItems({
        "Solid Color", "Aurora", "Breathing", "Rainbow Wave (Left)", "Rainbow Wave (Right)",
        "Neon Wave (Left)", "Neon Wave (Right)", "Sunset Wave (Left)", "Sunset Wave (Right)",
        "Audio Party", "Rainbow Cycle", "Rainbow Pinwheel", "Fire"
    });
    
    ui->stretch_combo->addItems({"None", "Fill", "Uniform", "Uniform to Fill"});
    
    // Connections
    connect(ui->device_list, &QListWidget::currentRowChanged, this, &OpenRGBWallpaperEngineWidget::OnDeviceSelected);
    connect(ui->add_btn, &QPushButton::clicked, this, &OpenRGBWallpaperEngineWidget::OnAddDevice);
    connect(ui->remove_btn, &QPushButton::clicked, this, &OpenRGBWallpaperEngineWidget::OnRemoveDevice);
    connect(ui->bg_color_btn, &QPushButton::clicked, this, &OpenRGBWallpaperEngineWidget::OnSelectBgColor);
    connect(ui->sd_color_btn, &QPushButton::clicked, this, &OpenRGBWallpaperEngineWidget::OnSelectSdColor);
    connect(ui->browse_btn, &QPushButton::clicked, this, &OpenRGBWallpaperEngineWidget::OnBrowseCoverImage);
    connect(ui->choose_btn, &QPushButton::clicked, this, &OpenRGBWallpaperEngineWidget::OnChooseCoverImage);
    connect(ui->save_btn, &QPushButton::clicked, this, &OpenRGBWallpaperEngineWidget::OnSaveChanges);
    connect(ui->apply_btn, &QPushButton::clicked, this, &OpenRGBWallpaperEngineWidget::OnApplyChanges);
    
    connect(ui->blur_slider, &QSlider::valueChanged, this, [this](int value) {
        ui->blur_value_label->setText(QString::number(value));
    });
    
    connect(ui->radius_slider, &QSlider::valueChanged, this, [this](int value) {
        ui->radius_value_label->setText(QString::number(value));
    });
    
    connect(ui->padding_slider, &QSlider::valueChanged, this, [this](int value) {
        ui->padding_value_label->setText(QString::number(value));
    });

    ui->fps_slider->setRange(WALLPAPER_FPS_MIN, WALLPAPER_FPS_MAX);
    connect(ui->fps_slider, &QSlider::valueChanged, this, [this](int value) {
        ui->fps_value_label->setText(QString::number(value));
    });
}

OpenRGBWallpaperEngineWidget::~OpenRGBWallpaperEngineWidget()
{
    delete ui;
}

void OpenRGBWallpaperEngineWidget::RefreshDevicesList()
{
    updating_ui = true;
    int prev_row = ui->device_list->currentRow();
    
    ui->device_list->clear();
    for (const auto& dev : plugin->devices)
    {
        ui->device_list->addItem(dev->name + " (" + dev->host + ":" + QString::number(dev->port) + ")");
    }
    
    if (prev_row >= 0 && prev_row < ui->device_list->count())
    {
        ui->device_list->setCurrentRow(prev_row);
    }
    else if (ui->device_list->count() > 0)
    {
        ui->device_list->setCurrentRow(0);
    }
    else
    {
        ui->detail_box->setEnabled(false);
        current_device_idx = -1;
    }
    updating_ui = false;
    
    // Explicitly load the active item to the form now that updating_ui guard is released
    LoadDeviceToForm(ui->device_list->currentRow());
}

void OpenRGBWallpaperEngineWidget::OnAddDevice()
{
    auto dev = std::make_unique<WallpaperDeviceConfig>();
    dev->name = "New Display";
    dev->port = 8133 + (int)plugin->devices.size();

    plugin->AddDevice(std::move(dev));
    RefreshDevicesList();
    ui->device_list->setCurrentRow(ui->device_list->count() - 1);
}

void OpenRGBWallpaperEngineWidget::OnRemoveDevice()
{
    int row = ui->device_list->currentRow();
    if (row < 0 || row >= (int)plugin->devices.size()) return;

    if (plugin->devices.size() <= 1)
    {
        QMessageBox::warning(this, "Cannot Remove", "You must keep at least one wallpaper device configuration.");
        return;
    }

    plugin->RemoveDevice(row);
    RefreshDevicesList();
}

void OpenRGBWallpaperEngineWidget::OnDeviceSelected(int index)
{
    if (updating_ui) return;
    LoadDeviceToForm(index);
}

void OpenRGBWallpaperEngineWidget::LoadDeviceToForm(int idx)
{
    if (idx < 0 || idx >= (int)plugin->devices.size())
    {
        ui->detail_box->setEnabled(false);
        current_device_idx = -1;
        return;
    }
    
    ui->detail_box->setEnabled(true);
    current_device_idx = idx;
    
    const WallpaperDeviceConfig& dev = *plugin->devices[idx];
    
    updating_ui = true;
    ui->name_edit->setText(dev.name);
    ui->host_edit->setText(dev.host);
    ui->port_spin->setValue(dev.port);
    ui->size_combo->setCurrentText(dev.size);
    ui->tier_combo->setCurrentText(dev.tier);
    ui->blur_slider->setValue(dev.blur);
    ui->blur_value_label->setText(QString::number(dev.blur));
    ui->shape_combo->setCurrentIndex(dev.shape);
    ui->radius_slider->setValue(dev.radius);
    ui->radius_value_label->setText(QString::number(dev.radius));
    ui->padding_slider->setValue(dev.padding);
    ui->padding_value_label->setText(QString::number(dev.padding));
    ui->cover_edit->setText(dev.cover_image);
    ui->shutdown_combo->setCurrentIndex(dev.shutdown_effect >= 0 && dev.shutdown_effect <= 12 ? dev.shutdown_effect : 0);
    ui->fps_checkbox->setChecked(dev.show_fps);
    ui->fps_slider->setValue(dev.fps);
    ui->fps_value_label->setText(QString::number(dev.fps));
    ui->stretch_combo->setCurrentIndex(dev.cover_stretch >= 0 && dev.cover_stretch <= 3 ? dev.cover_stretch : 2);
    
    bg_color = QColor(dev.bg_color);
    sd_color = QColor(dev.shutdown_color);
    UpdateColorButtonText(ui->bg_color_btn, bg_color);
    UpdateColorButtonText(ui->sd_color_btn, sd_color);
    
    updating_ui = false;
}

void OpenRGBWallpaperEngineWidget::OnSelectBgColor()
{
    QColor chosen = QColorDialog::getColor(bg_color, this, "Choose Background Color");
    if (chosen.isValid())
    {
        bg_color = chosen;
        UpdateColorButtonText(ui->bg_color_btn, bg_color);
    }
}

void OpenRGBWallpaperEngineWidget::OnSelectSdColor()
{
    QColor chosen = QColorDialog::getColor(sd_color, this, "Choose Shutdown Color");
    if (chosen.isValid())
    {
        sd_color = chosen;
        UpdateColorButtonText(ui->sd_color_btn, sd_color);
    }
}

void OpenRGBWallpaperEngineWidget::OnBrowseCoverImage()
{
    QString file_path = QFileDialog::getOpenFileName(
        this,
        "Select Cover Image File",
        ui->cover_edit->text(),
        "Image Files (*.png *.jpg *.jpeg *.bmp);;All Files (*)"
    );
    if (file_path.isEmpty()) return;

    // The settings packet stores the cover path length in a single byte
    int path_bytes = file_path.toUtf8().size();
    if (path_bytes > WALLPAPER_COVER_MAX_BYTES)
    {
        QMessageBox::warning(this, "Cover Image Path Too Long",
            QString("The selected file's full path is %1 bytes, but the wallpaper can only receive up to %2 bytes.\n\n"
                    "Non-English characters take 2-4 bytes each, so a path can be over the limit with fewer than %2 characters.\n\n"
                    "Move or rename the image so its full path is shorter, then select it again.\n\n%3")
                .arg(path_bytes)
                .arg(WALLPAPER_COVER_MAX_BYTES)
                .arg(file_path));
        return;
    }

    ui->cover_edit->setText(file_path);
}

void OpenRGBWallpaperEngineWidget::OnChooseCoverImage()
{
    CoverImagePickerDialog dialog(ui->cover_edit->text().trimmed(), this);
    if (dialog.exec() == QDialog::Accepted && !dialog.SelectedUrl().isEmpty())
    {
        ui->cover_edit->setText(dialog.SelectedUrl());
    }
}

void OpenRGBWallpaperEngineWidget::UpdateColorButtonText(QPushButton* btn, const QColor& color)
{
    btn->setText(color.name().toUpper());
    btn->setStyleSheet(QString("background-color: %1; color: %2; font-weight: bold; border: 1px solid #777;")
        .arg(color.name())
        .arg(color.lightness() > 128 ? "black" : "white"));
}

void OpenRGBWallpaperEngineWidget::SaveFormToDevice(int idx)
{
    if (idx < 0 || idx >= (int)plugin->devices.size()) return;
    
    std::lock_guard<std::mutex> lock(plugin->config_mutex);
    WallpaperDeviceConfig& dev = *plugin->devices[idx];
    dev.name            = ui->name_edit->text().trimmed();
    dev.host            = ui->host_edit->text().trimmed();
    dev.port            = ui->port_spin->value();
    dev.size            = ui->size_combo->currentText();
    dev.tier            = ui->tier_combo->currentText();
    dev.blur            = ui->blur_slider->value();
    dev.shape           = ui->shape_combo->currentIndex();
    dev.radius          = ui->radius_slider->value();
    dev.padding         = ui->padding_slider->value();
    dev.bg_color        = bg_color.name();
    dev.shutdown_color  = sd_color.name();
    dev.cover_image     = ui->cover_edit->text().trimmed();
    dev.shutdown_effect = ui->shutdown_combo->currentIndex();
    dev.show_fps        = ui->fps_checkbox->isChecked();
    dev.fps             = ui->fps_slider->value();
    dev.cover_stretch   = ui->stretch_combo->currentIndex();
}

void OpenRGBWallpaperEngineWidget::OnApplyChanges()
{
    if (current_device_idx < 0 || current_device_idx >= (int)plugin->devices.size()) return;
    
    SaveFormToDevice(current_device_idx);
    
    plugin->SaveConfig();
    plugin->SendRGBData(*plugin->devices[current_device_idx]);
    
    // Refresh item label in list
    updating_ui = true;
    const WallpaperDeviceConfig& dev = *plugin->devices[current_device_idx];
    ui->device_list->item(current_device_idx)->setText(dev.name + " (" + dev.host + ":" + QString::number(dev.port) + ")");
    updating_ui = false;
}

void OpenRGBWallpaperEngineWidget::OnSaveChanges()
{
    if (current_device_idx < 0 || current_device_idx >= (int)plugin->devices.size()) return;
    
    SaveFormToDevice(current_device_idx);
    
    plugin->SaveConfig();
    plugin->ApplyControllers();
    
    // Refresh item label in list
    updating_ui = true;
    const WallpaperDeviceConfig& dev = *plugin->devices[current_device_idx];
    ui->device_list->item(current_device_idx)->setText(dev.name + " (" + dev.host + ":" + QString::number(dev.port) + ")");
    updating_ui = false;
}
