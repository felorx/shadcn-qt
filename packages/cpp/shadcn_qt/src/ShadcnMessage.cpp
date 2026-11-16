// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#include "shadcn_qt/ShadcnMessage.h"

#include <QtWidgets/QVBoxLayout>

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnMessage::ShadcnMessage(const QString& author, const QString& content, QWidget* parent)
    : QFrame(parent)
{
    detail::tagComponent(this, QStringLiteral("message"), QStringLiteral("shadcn-qt-message"));

    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(4);

    m_authorLabel = new ShadcnLabel(author, this);
    m_authorLabel->setVariant(QStringLiteral("small"));
    m_bubble = new ShadcnBubble(content, this);

    m_layout->addWidget(m_authorLabel);
    m_layout->addWidget(m_bubble);
}

QString ShadcnMessage::author() const
{
    return m_authorLabel->text();
}

void ShadcnMessage::setAuthor(const QString& author)
{
    m_authorLabel->setText(author);
    detail::refreshStyle(this);
}

QString ShadcnMessage::content() const
{
    return m_bubble->text();
}

void ShadcnMessage::setContent(const QString& content)
{
    m_bubble->setText(content);
}

}  // namespace shadcn_qt
