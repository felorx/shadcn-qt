// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#pragma once

#ifndef SHADCN_QT_MESSAGE_H
#define SHADCN_QT_MESSAGE_H

#include <QtWidgets/QFrame>

#include "shadcn_qt/ShadcnBubble.h"
#include "shadcn_qt/ShadcnLabel.h"

class QVBoxLayout;

namespace shadcn_qt {

/// An author line above one chat bubble.
class ShadcnMessage : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString author READ author WRITE setAuthor)
    Q_PROPERTY(QString content READ content WRITE setContent)

public:
    explicit ShadcnMessage(const QString& author = QStringLiteral("Ada"),
                           const QString& content = QStringLiteral("Message"),
                           QWidget* parent = nullptr);

    QString author() const;
    void setAuthor(const QString& author);
    QString content() const;
    void setContent(const QString& content);

    ShadcnBubble* bubble() const { return m_bubble; }
    ShadcnLabel* authorLabel() const { return m_authorLabel; }
    QVBoxLayout* contentLayout() const { return m_layout; }

private:
    ShadcnLabel* m_authorLabel = nullptr;
    ShadcnBubble* m_bubble = nullptr;
    QVBoxLayout* m_layout = nullptr;
};

}  // namespace shadcn_qt

#endif  // SHADCN_QT_MESSAGE_H
