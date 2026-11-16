// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#pragma once

#ifndef SHADCN_QT_ATTACHMENT_H
#define SHADCN_QT_ATTACHMENT_H

#include <QtWidgets/QFrame>

#include "shadcn_qt/ShadcnLabel.h"
#include "shadcn_qt/ShadcnPushButton.h"

class QHBoxLayout;

namespace shadcn_qt {

/// A file chip with a name, a detail line, and a remove button.
class ShadcnAttachment : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString name READ name WRITE setName)
    Q_PROPERTY(QString detail READ detail WRITE setDetail)

public:
    explicit ShadcnAttachment(QWidget* parent = nullptr,
                              const QString& name = QStringLiteral("attachment"),
                              const QString& detail = QString());
    explicit ShadcnAttachment(const QString& name, QWidget* parent = nullptr);

    QString name() const;
    void setName(const QString& name);
    QString detail() const;
    void setDetail(const QString& detail);

    ShadcnLabel* nameLabel() const { return m_nameLabel; }
    ShadcnLabel* detailLabel() const { return m_detailLabel; }
    ShadcnPushButton* removeButton() const { return m_removeButton; }
    QHBoxLayout* rowLayout() const { return m_rowLayout; }

signals:
    void removed();

private:
    void build(const QString& name, const QString& detail);

    ShadcnLabel* m_nameLabel = nullptr;
    ShadcnLabel* m_detailLabel = nullptr;
    ShadcnPushButton* m_removeButton = nullptr;
    QHBoxLayout* m_rowLayout = nullptr;
};

}  // namespace shadcn_qt

#endif  // SHADCN_QT_ATTACHMENT_H
