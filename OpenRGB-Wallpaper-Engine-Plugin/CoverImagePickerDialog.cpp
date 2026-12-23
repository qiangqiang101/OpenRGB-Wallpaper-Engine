/*----------------------------------------------------------*\
| CoverImagePickerDialog.cpp                                 |
|                                                            |
|   Gallery of the built-in cover images (coverimages.md)    |
|                                                            |
|   This file is part of the OpenRGB Wallpaper Plugin project|
|   SPDX-License-Identifier: GPL-2.0-or-later                |
\*----------------------------------------------------------*/

#include "CoverImagePickerDialog.h"
#include <QComboBox>
#include <QDialogButtonBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPainter>
#include <QPixmap>
#include <QPushButton>
#include <QVBoxLayout>
#include <map>
#include <vector>

namespace
{
    struct CoverImageDownload
    {
        const char* resolution;
        const char* url;
    };

    struct CoverImageEntry
    {
        const char*                     category;
        const char*                     name;
        const char*                     thumbnail;  // Qt resource path, empty if none
        std::vector<CoverImageDownload> downloads;
    };

    // Generated at configure time from coverimages.md
    const std::vector<CoverImageEntry>& Catalog()
    {
        static const std::vector<CoverImageEntry> catalog = {
#include "CoverImageCatalog.inc"
        };
        return catalog;
    }

    const QSize THUMBNAIL_SIZE(192, 108);

    QPixmap LoadThumbnail(const char* resource_path)
    {
        QPixmap pixmap;
        if (resource_path[0] != '\0' && pixmap.load(QString::fromUtf8(resource_path)))
        {
            return pixmap;
        }

        pixmap = QPixmap(THUMBNAIL_SIZE);
        pixmap.fill(QColor(60, 60, 60));
        QPainter painter(&pixmap);
        painter.setPen(QColor(180, 180, 180));
        painter.drawText(pixmap.rect(), Qt::AlignCenter, "No preview");
        return pixmap;
    }
}

CoverImagePickerDialog::CoverImagePickerDialog(const QString& current_url, QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Choose Cover Image");
    resize(940, 640);

    category_combo = new QComboBox(this);
    category_combo->addItem("All");

    image_list = new QListWidget(this);
    image_list->setViewMode(QListView::IconMode);
    image_list->setIconSize(THUMBNAIL_SIZE);
    image_list->setGridSize(QSize(THUMBNAIL_SIZE.width() + 16, THUMBNAIL_SIZE.height() + 32));
    image_list->setResizeMode(QListView::Adjust);
    image_list->setMovement(QListView::Static);
    image_list->setUniformItemSizes(true);
    image_list->setSelectionMode(QAbstractItemView::SingleSelection);

    // Number images within each category, as coverimages.md does
    std::map<QString, int> category_counts;
    const std::vector<CoverImageEntry>& catalog = Catalog();
    for (int idx = 0; idx < (int)catalog.size(); ++idx)
    {
        const CoverImageEntry& entry = catalog[idx];
        QString category = QString::fromUtf8(entry.category);
        if (category_combo->findText(category) < 0)
        {
            category_combo->addItem(category);
        }

        QStringList resolutions;
        for (const CoverImageDownload& download : entry.downloads)
        {
            resolutions << QString::fromUtf8(download.resolution);
        }

        QListWidgetItem* item = new QListWidgetItem(QIcon(LoadThumbnail(entry.thumbnail)),
            QString("%1 %2").arg(category).arg(++category_counts[category]), image_list);
        item->setData(Qt::UserRole, idx);
        item->setToolTip(resolutions.join(", "));
        item->setTextAlignment(Qt::AlignHCenter);
    }

    resolution_combo = new QComboBox(this);
    resolution_combo->setEnabled(false);

    button_box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    button_box->button(QDialogButtonBox::Ok)->setEnabled(false);

    QHBoxLayout* top_layout = new QHBoxLayout();
    top_layout->addWidget(new QLabel("Category:", this));
    top_layout->addWidget(category_combo);
    top_layout->addStretch();

    QHBoxLayout* bottom_layout = new QHBoxLayout();
    bottom_layout->addWidget(new QLabel("Resolution:", this));
    bottom_layout->addWidget(resolution_combo);
    bottom_layout->addStretch();
    bottom_layout->addWidget(button_box);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addLayout(top_layout);
    layout->addWidget(image_list);
    layout->addWidget(new QLabel("The wallpaper downloads the selected image from GitHub.", this));
    layout->addLayout(bottom_layout);

    connect(category_combo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &CoverImagePickerDialog::OnCategoryChanged);
    connect(image_list, &QListWidget::currentItemChanged, this, [this](QListWidgetItem* current, QListWidgetItem*) { OnImageChanged(current); });
    connect(image_list, &QListWidget::itemDoubleClicked, this, &QDialog::accept);
    connect(button_box, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(button_box, &QDialogButtonBox::rejected, this, &QDialog::reject);

    SelectUrl(current_url);
}

QString CoverImagePickerDialog::SelectedUrl() const
{
    return resolution_combo->currentData().toString();
}

void CoverImagePickerDialog::OnCategoryChanged(int index)
{
    QString category = category_combo->itemText(index);
    for (int row = 0; row < image_list->count(); ++row)
    {
        QListWidgetItem* item = image_list->item(row);
        const CoverImageEntry& entry = Catalog()[item->data(Qt::UserRole).toInt()];
        item->setHidden(index != 0 && QString::fromUtf8(entry.category) != category);
    }

    QListWidgetItem* current = image_list->currentItem();
    if (current && current->isHidden())
    {
        image_list->setCurrentItem(nullptr);
    }
}

void CoverImagePickerDialog::OnImageChanged(QListWidgetItem* item)
{
    resolution_combo->clear();

    if (item)
    {
        const CoverImageEntry& entry = Catalog()[item->data(Qt::UserRole).toInt()];
        for (const CoverImageDownload& download : entry.downloads)
        {
            resolution_combo->addItem(QString::fromUtf8(download.resolution), QString::fromUtf8(download.url));
        }
    }

    bool has_choice = resolution_combo->count() > 0;
    resolution_combo->setEnabled(resolution_combo->count() > 1);
    button_box->button(QDialogButtonBox::Ok)->setEnabled(has_choice);
}

void CoverImagePickerDialog::SelectUrl(const QString& url)
{
    if (url.isEmpty()) return;

    for (int row = 0; row < image_list->count(); ++row)
    {
        QListWidgetItem* item = image_list->item(row);
        const CoverImageEntry& entry = Catalog()[item->data(Qt::UserRole).toInt()];
        for (int res = 0; res < (int)entry.downloads.size(); ++res)
        {
            if (url == QString::fromUtf8(entry.downloads[res].url))
            {
                image_list->setCurrentItem(item);
                resolution_combo->setCurrentIndex(res);
                image_list->scrollToItem(item);
                return;
            }
        }
    }
}
