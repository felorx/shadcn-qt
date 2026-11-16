// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#include "shadcn_qt/ShadcnAttachment.h"

#include <QtWidgets/QHBoxLayout>

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnAttachment::ShadcnAttachment(QWidget* parent, const QString& name, const QString& detail)
    : QFrame(parent)
{
    build(name, detail);
}

ShadcnAttachment::ShadcnAttachment(const QString& name, QWidget* parent)
    : QFrame(parent)
{
    build(name, QString());
}

void ShadcnAttachment::build(const QString& name, const QString& detail)
{
    detail::tagComponent(this, QStringLiteral("attachment"), QStringLiteral("shadcn-qt-attachment"));

    m_rowLayout = new QHBoxLayout(this);
    m_rowLayout->setContentsMargins(12, 8, 8, 8);
    m_rowLayout->setSpacing(8);

    m_nameLabel = new ShadcnLabel(name, this);
    m_nameLabel->setVariant(QStringLiteral("small"));
    m_detailLabel = new ShadcnLabel(detail, this);
    m_detailLabel->setVariant(QStringLiteral("muted"));
    m_detailLabel->setVisible(!detail.isEmpty());

    m_removeButton = new ShadcnPushButton(QStringLiteral("x"), this);
    m_removeButton->setVariant(QStringLiteral("ghost"));
    m_removeButton->setShadcnSize(QStringLiteral("icon"));
    m_removeButton->setAccessibleName(QStringLiteral("Remove attachment"));
    connect(m_removeButton, &QPushButton::clicked, this, &ShadcnAttachment::removed);

    m_rowLayout->addWidget(m_nameLabel);
    m_rowLayout->addWidget(m_detailLabel, 1);
    m_rowLayout->addWidget(m_removeButton);
}

QString ShadcnAttachment::name() const
{
    return m_nameLabel->text();
}

void ShadcnAttachment::setName(const QString& name)
{
    m_nameLabel->setText(name);
    detail::refreshStyle(this);
}

QString ShadcnAttachment::detail() const
{
    return m_detailLabel->text();
}

void ShadcnAttachment::setDetail(const QString& detail)
{
    m_detailLabel->setText(detail);
    m_detailLabel->setVisible(!detail.isEmpty());
    detail::refreshStyle(this);
}

}  // namespace shadcn_qt
