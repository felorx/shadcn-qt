// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#pragma once

#ifndef SHADCN_QT_DATA_TABLE_H
#define SHADCN_QT_DATA_TABLE_H

#include <QtWidgets/QTableWidget>

namespace shadcn_qt {

/// A table with header labels, row access, and an activation signal.
class ShadcnDataTable : public QTableWidget {
    Q_OBJECT

public:
    explicit ShadcnDataTable(QWidget* parent = nullptr);

    void setRows(const QStringList& headers, const QList<QStringList>& rows);
    QStringList headers() const;
    QStringList rowData(int row) const;
    void activateRow(int row);

signals:
    void rowActivated(int row);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QString emptyText() const;
};

}  // namespace shadcn_qt

#endif  // SHADCN_QT_DATA_TABLE_H
