// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#include "shadcn_qt/ShadcnDataTable.h"

#include <QtGui/QPainter>
#include <QtWidgets/QHeaderView>

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnDataTable::ShadcnDataTable(QWidget* parent)
    : QTableWidget(parent)
{
    detail::tagComponent(this, QStringLiteral("data-table"),
                         QStringLiteral("shadcn-qt-data-table"));
    setSelectionBehavior(QAbstractItemView::SelectRows);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setAlternatingRowColors(false);
    setShowGrid(false);
    setWordWrap(false);
    verticalHeader()->setVisible(false);
    verticalHeader()->setDefaultSectionSize(40);
    horizontalHeader()->setFixedHeight(40);
    horizontalHeader()->setStretchLastSection(false);
    horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    connect(this, &QTableWidget::doubleClicked, this, [this](const QModelIndex& index) {
        if (index.isValid()) {
            activateRow(index.row());
        }
    });
}

void ShadcnDataTable::setRows(const QStringList& headers, const QList<QStringList>& rows)
{
    clearContents();
    setColumnCount(headers.size());
    setRowCount(rows.size());
    setHorizontalHeaderLabels(headers);
    for (int row = 0; row < rows.size(); ++row) {
        const QStringList values = rows.at(row);
        for (int column = 0; column < headers.size() && column < values.size(); ++column) {
            setItem(row, column, new QTableWidgetItem(values.at(column)));
        }
    }
    resizeColumnsToContents();
    viewport()->update();
}

QStringList ShadcnDataTable::headers() const
{
    QStringList labels;
    for (int column = 0; column < columnCount(); ++column) {
        labels.append(horizontalHeaderItem(column) == nullptr
                          ? QString()
                          : horizontalHeaderItem(column)->text());
    }
    return labels;
}

QStringList ShadcnDataTable::rowData(int row) const
{
    QStringList values;
    if (row < 0 || row >= rowCount()) {
        qWarning("row %d is outside the table", row);
        return values;
    }
    for (int column = 0; column < columnCount(); ++column) {
        values.append(item(row, column) == nullptr ? QString() : item(row, column)->text());
    }
    return values;
}

void ShadcnDataTable::activateRow(int row)
{
    if (row < 0 || row >= rowCount()) {
        qWarning("row %d is outside the table", row);
        return;
    }
    selectRow(row);
    emit rowActivated(row);
}

QString ShadcnDataTable::emptyText() const
{
    return rowCount() == 0 ? QStringLiteral("No rows") : QString();
}

void ShadcnDataTable::paintEvent(QPaintEvent* event)
{
    QTableWidget::paintEvent(event);
    const QString text = emptyText();
    if (text.isEmpty()) {
        return;
    }
    QPainter painter(viewport());
    painter.setPen(palette().color(QPalette::PlaceholderText));
    painter.drawText(viewport()->rect(), Qt::AlignCenter, text);
}

}  // namespace shadcn_qt
