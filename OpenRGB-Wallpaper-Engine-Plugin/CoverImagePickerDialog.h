/*----------------------------------------------------------*\
| CoverImagePickerDialog.h                                   |
|                                                            |
|   Gallery of the built-in cover images (coverimages.md)    |
|                                                            |
|   This file is part of the OpenRGB Wallpaper Plugin project|
|   SPDX-License-Identifier: GPL-2.0-or-later                |
\*----------------------------------------------------------*/

#pragma once

#include <QDialog>
#include <QString>

class QComboBox;
class QDialogButtonBox;
class QListWidget;
class QListWidgetItem;

class CoverImagePickerDialog : public QDialog
{
    Q_OBJECT

public:
    explicit CoverImagePickerDialog(const QString& current_url, QWidget* parent = nullptr);

    // URL of the chosen image at the chosen resolution
    QString SelectedUrl() const;

private:
    QComboBox*          category_combo;
    QListWidget*        image_list;
    QComboBox*          resolution_combo;
    QDialogButtonBox*   button_box;

    void                OnCategoryChanged(int index);
    void                OnImageChanged(QListWidgetItem* item);
    void                SelectUrl(const QString& url);
};
