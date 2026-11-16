// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#include "shadcn_qt/ShadcnSidebar.h"

#include <QtWidgets/QVBoxLayout>

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnSidebar::ShadcnSidebar(QWidget* parent, const QString& side, bool collapsed)
    : QFrame(parent)
{
    detail::tagComponent(this, QStringLiteral("sidebar"), QStringLiteral("shadcn-qt-sidebar"));
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(12, 12, 12, 12);
    m_layout->setSpacing(6);
    m_side = side == QLatin1String("right") ? QStringLiteral("right") : QStringLiteral("left");
    m_collapsed = collapsed;
    syncWidth();
    detail::refreshStyle(this);
}

void ShadcnSidebar::addWidget(QWidget* widget)
{
    m_layout->addWidget(widget);
}

void ShadcnSidebar::addStretch(int stretch)
{
    m_layout->addStretch(stretch);
}

void ShadcnSidebar::setSide(const QString& side)
{
    if (side != QLatin1String("left") && side != QLatin1String("right")) {
        qWarning("unsupported side value %s", qPrintable(side));
        return;
    }
    detail::setChoiceProperty(this, "side", m_side, side, {"left", "right"});
}

void ShadcnSidebar::setCollapsed(bool collapsed)
{
    if (collapsed == m_collapsed) {
        return;
    }
    m_collapsed = collapsed;
    for (QWidget* child : findChildren<QWidget*>(QString(), Qt::FindDirectChildrenOnly)) {
        if (child->layout() == nullptr) {
            child->setVisible(!m_collapsed);
        }
    }
    syncWidth();
    detail::refreshStyle(this);
    emit collapsedChanged(m_collapsed);
}

void ShadcnSidebar::syncWidth()
{
    if (m_collapsed) {
        setFixedWidth(48);
    } else {
        setMinimumWidth(200);
        setMaximumWidth(QWIDGETSIZE_MAX);
    }
}

}  // namespace shadcn_qt
