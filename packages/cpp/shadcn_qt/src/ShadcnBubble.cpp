// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#include "shadcn_qt/ShadcnBubble.h"

#include <QtWidgets/QHBoxLayout>

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnBubble::ShadcnBubble(const QString& text, QWidget* parent)
    : QFrame(parent)
{
    detail::tagComponent(this, QStringLiteral("bubble"), QStringLiteral("shadcn-qt-bubble"));

    m_rowLayout = new QHBoxLayout(this);
    m_rowLayout->setContentsMargins(0, 0, 0, 0);
    m_rowLayout->setSpacing(0);

    m_contentLabel = new ShadcnLabel(text, this);
    m_contentLabel->setWordWrap(true);
    m_rowLayout->addWidget(m_contentLabel, 0, Qt::AlignLeft);
    m_rowLayout->addStretch(1);

}

QString ShadcnBubble::text() const
{
    return m_contentLabel->text();
}

void ShadcnBubble::setText(const QString& text)
{
    m_contentLabel->setText(text);
}

void ShadcnBubble::setVariant(const QString& variant)
{
    detail::setChoiceProperty(this, "variant", m_variant, variant,
                              {"default", "secondary", "muted"});
}

void ShadcnBubble::setAlignment(const QString& alignment)
{
    if (alignment == m_alignment) {
        return;
    }
    if (alignment != QLatin1String("start") && alignment != QLatin1String("end")) {
        qWarning("unsupported alignment value %s", qPrintable(alignment));
        return;
    }
    m_alignment = alignment;
    setProperty("alignment", m_alignment);
    // The bubble hugs the start or the end of its row.
    QLayoutItem* stretch = nullptr;
    QLayoutItem* bubble = nullptr;
    for (int index = 0; index < m_rowLayout->count(); ++index) {
        QLayoutItem* item = m_rowLayout->itemAt(index);
        if (item->widget() == m_contentLabel) {
            bubble = item;
        } else if (item->spacerItem() != nullptr) {
            stretch = item;
        }
    }
    if (bubble != nullptr && stretch != nullptr) {
        m_rowLayout->removeItem(bubble);
        m_rowLayout->removeItem(stretch);
        if (m_alignment == QLatin1String("end")) {
            m_rowLayout->addItem(stretch);
            m_rowLayout->addWidget(m_contentLabel, 0, Qt::AlignRight);
        } else {
            m_rowLayout->addWidget(m_contentLabel, 0, Qt::AlignLeft);
            m_rowLayout->addItem(stretch);
        }
    }
    detail::refreshStyle(this);
}

}  // namespace shadcn_qt
