// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#pragma once

#ifndef SHADCN_QT_BUBBLE_H
#define SHADCN_QT_BUBBLE_H

#include <QtWidgets/QFrame>

#include "shadcn_qt/ShadcnLabel.h"

class QHBoxLayout;

namespace shadcn_qt {

/// One chat bubble, aligned to the start or the end of its row.
class ShadcnBubble : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString content READ text WRITE setText)
    Q_PROPERTY(QString variant READ variant WRITE setVariant)
    Q_PROPERTY(QString alignment READ alignment WRITE setAlignment)

public:
    explicit ShadcnBubble(const QString& text = QStringLiteral("Message"),
                          QWidget* parent = nullptr);

    QString text() const;
    void setText(const QString& text);
    QString variant() const { return m_variant; }
    void setVariant(const QString& variant);
    QString alignment() const { return m_alignment; }
    void setAlignment(const QString& alignment);

    ShadcnLabel* contentLabel() const { return m_contentLabel; }
    QHBoxLayout* rowLayout() const { return m_rowLayout; }

private:
    ShadcnLabel* m_contentLabel = nullptr;
    QHBoxLayout* m_rowLayout = nullptr;
    QString m_variant = QStringLiteral("default");
    QString m_alignment = QStringLiteral("start");
};

}  // namespace shadcn_qt

#endif  // SHADCN_QT_BUBBLE_H
