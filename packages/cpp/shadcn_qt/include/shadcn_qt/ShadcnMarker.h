// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#pragma once

#ifndef SHADCN_QT_MARKER_H
#define SHADCN_QT_MARKER_H

#include <QtWidgets/QLabel>

namespace shadcn_qt {

/// A small badge-like status marker.
class ShadcnMarker : public QLabel {
    Q_OBJECT
    Q_PROPERTY(QString variant READ variant WRITE setVariant)

public:
    explicit ShadcnMarker(const QString& text = QStringLiteral("Status"),
                          QWidget* parent = nullptr);

    QString variant() const { return m_variant; }
    void setVariant(const QString& variant);

    static QStringList supportedVariants();

private:
    QString m_variant = QStringLiteral("default");
};

}  // namespace shadcn_qt

#endif  // SHADCN_QT_MARKER_H
