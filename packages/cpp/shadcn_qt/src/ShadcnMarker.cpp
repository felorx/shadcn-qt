// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#include "shadcn_qt/ShadcnMarker.h"

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnMarker::ShadcnMarker(const QString& text, QWidget* parent)
    : QLabel(text, parent)
{
    detail::tagComponent(this, QStringLiteral("marker"), QStringLiteral("shadcn-qt-marker"));
    setAlignment(Qt::AlignCenter);
}

QStringList ShadcnMarker::supportedVariants()
{
    return {QStringLiteral("default"), QStringLiteral("success"),
            QStringLiteral("warning"), QStringLiteral("destructive")};
}

void ShadcnMarker::setVariant(const QString& variant)
{
    detail::setChoiceProperty(this, "variant", m_variant, variant,
                              {"default", "success", "warning", "destructive"});
}

}  // namespace shadcn_qt
