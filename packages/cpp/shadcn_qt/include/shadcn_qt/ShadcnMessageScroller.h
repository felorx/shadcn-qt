// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#pragma once

#ifndef SHADCN_QT_MESSAGE_SCROLLER_H
#define SHADCN_QT_MESSAGE_SCROLLER_H

#include <QtWidgets/QScrollArea>

#include "shadcn_qt/ShadcnMessage.h"

class QVBoxLayout;

namespace shadcn_qt {

/// A scroll area that stacks messages and can pin itself to the newest one.
class ShadcnMessageScroller : public QScrollArea {
    Q_OBJECT

public:
    explicit ShadcnMessageScroller(QWidget* parent = nullptr);

    ShadcnMessage* addMessage(const QString& author, const QString& content);
    QList<ShadcnMessage*> messages() const;
    void scrollToBottom();

    QVBoxLayout* contentLayout() const { return m_layout; }

private:
    QVBoxLayout* m_layout = nullptr;
};

}  // namespace shadcn_qt

#endif  // SHADCN_QT_MESSAGE_SCROLLER_H
