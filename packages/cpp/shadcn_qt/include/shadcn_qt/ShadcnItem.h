// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#pragma once

#ifndef SHADCN_QT_ITEM_H
#define SHADCN_QT_ITEM_H

#include <QtWidgets/QFrame>

#include "shadcn_qt/ShadcnLabel.h"

class QHBoxLayout;

namespace shadcn_qt {

/// Media, a title, a description, and an action in one row.
class ShadcnItem : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(QString description READ description WRITE setDescription)

public:
    explicit ShadcnItem(QWidget* parent = nullptr,
                        const QString& title = QStringLiteral("Item"),
                        const QString& description = QString());

    QString title() const;
    void setTitle(const QString& title);
    QString description() const;
    void setDescription(const QString& description);

    ShadcnLabel* media() const { return m_media; }
    ShadcnLabel* titleLabel() const { return m_titleLabel; }
    ShadcnLabel* descriptionLabel() const { return m_descriptionLabel; }
    QWidget* action() const { return m_action; }
    void setAction(QWidget* action);
    QHBoxLayout* contentLayout() const { return m_contentLayout; }

private:
    ShadcnLabel* m_media = nullptr;
    ShadcnLabel* m_titleLabel = nullptr;
    ShadcnLabel* m_descriptionLabel = nullptr;
    QWidget* m_action = nullptr;
    QHBoxLayout* m_contentLayout = nullptr;
};

}  // namespace shadcn_qt

#endif  // SHADCN_QT_ITEM_H
