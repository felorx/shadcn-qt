// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#pragma once

#ifndef SHADCN_QT_SIDEBAR_H
#define SHADCN_QT_SIDEBAR_H

#include <QtWidgets/QFrame>

class QVBoxLayout;

namespace shadcn_qt {

/// A vertical rail that docks to the left or the right and can collapse.
class ShadcnSidebar : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString side READ side WRITE setSide)
    Q_PROPERTY(bool collapsed READ isCollapsed WRITE setCollapsed)

public:
    explicit ShadcnSidebar(QWidget* parent = nullptr,
                           const QString& side = QStringLiteral("left"),
                           bool collapsed = false);

    void addWidget(QWidget* widget);
    void addStretch(int stretch = 1);
    QString side() const { return m_side; }
    void setSide(const QString& side);
    bool isCollapsed() const { return m_collapsed; }
    void setCollapsed(bool collapsed);

    QVBoxLayout* contentLayout() const { return m_layout; }

signals:
    void collapsedChanged(bool collapsed);

private:
    void syncWidth();

    QVBoxLayout* m_layout = nullptr;
    QString m_side = QStringLiteral("left");
    bool m_collapsed = false;
};

}  // namespace shadcn_qt

#endif  // SHADCN_QT_SIDEBAR_H
