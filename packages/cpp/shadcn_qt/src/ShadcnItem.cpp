// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#include "shadcn_qt/ShadcnItem.h"

#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QVBoxLayout>

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnItem::ShadcnItem(QWidget* parent, const QString& title, const QString& description)
    : QFrame(parent)
{
    detail::tagComponent(this, QStringLiteral("item"), QStringLiteral("shadcn-qt-item"));

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(12, 12, 12, 12);
    layout->setSpacing(12);

    m_media = new ShadcnLabel(QString(), this);
    m_media->setFixedWidth(40);
    m_media->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_media);

    auto* content = new QWidget(this);
    m_contentLayout = new QHBoxLayout(content);
    m_contentLayout->setContentsMargins(0, 0, 0, 0);
    m_contentLayout->setSpacing(8);

    auto* text = new QVBoxLayout();
    text->setContentsMargins(0, 0, 0, 0);
    text->setSpacing(4);
    m_titleLabel = new ShadcnLabel(title, content);
    m_titleLabel->setVariant(QStringLiteral("small"));
    m_descriptionLabel = new ShadcnLabel(description, content);
    m_descriptionLabel->setVariant(QStringLiteral("muted"));
    m_descriptionLabel->setVisible(!description.isEmpty());
    text->addWidget(m_titleLabel);
    text->addWidget(m_descriptionLabel);
    m_contentLayout->addLayout(text, 1);

    layout->addWidget(content, 1);

    m_action = new QWidget(this);
    m_action->setFixedWidth(0);
    layout->addWidget(m_action, 0, Qt::AlignVCenter);
}

QString ShadcnItem::title() const
{
    return m_titleLabel->text();
}

void ShadcnItem::setTitle(const QString& title)
{
    if (m_titleLabel->text() == title) {
        return;
    }
    m_titleLabel->setText(title);
    detail::refreshStyle(this);
}

QString ShadcnItem::description() const
{
    return m_descriptionLabel->text();
}

void ShadcnItem::setDescription(const QString& description)
{
    if (m_descriptionLabel->text() == description) {
        return;
    }
    m_descriptionLabel->setText(description);
    m_descriptionLabel->setVisible(!description.isEmpty());
    detail::refreshStyle(this);
}

void ShadcnItem::setAction(QWidget* action)
{
    if (action == m_action) {
        return;
    }
    if (m_action != nullptr && m_action->parentWidget() == this) {
        m_action->deleteLater();
    }
    m_action = action;
    if (m_action == nullptr) {
        m_action = new QWidget(this);
        m_action->setFixedWidth(0);
    }
    static_cast<QHBoxLayout*>(layout())->addWidget(m_action, 0, Qt::AlignVCenter);
    detail::refreshStyle(this);
}

}  // namespace shadcn_qt
