// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#include "shadcn_qt/ShadcnMessageScroller.h"

#include <QtWidgets/QScrollBar>
#include <QtWidgets/QVBoxLayout>

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnMessageScroller::ShadcnMessageScroller(QWidget* parent)
    : QScrollArea(parent)
{
    detail::tagComponent(this, QStringLiteral("message-scroller"),
                         QStringLiteral("shadcn-qt-message-scroller"));
    setWidgetResizable(true);
    setFrameShape(QFrame::NoFrame);

    auto* view = new QWidget(this);
    m_layout = new QVBoxLayout(view);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(12);
    m_layout->addStretch(1);
    setWidget(view);
}

ShadcnMessage* ShadcnMessageScroller::addMessage(const QString& author, const QString& content)
{
    auto* message = new ShadcnMessage(author, content, widget());
    // Keep the trailing stretch last so messages stack from the top.
    m_layout->insertWidget(m_layout->count() - 1, message);
    return message;
}

QList<ShadcnMessage*> ShadcnMessageScroller::messages() const
{
    return widget()->findChildren<ShadcnMessage*>();
}

void ShadcnMessageScroller::scrollToBottom()
{
    QScrollBar* bar = verticalScrollBar();
    bar->setValue(bar->maximum());
}

}  // namespace shadcn_qt
