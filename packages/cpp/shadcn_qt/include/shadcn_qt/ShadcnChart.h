// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#pragma once

#ifndef SHADCN_QT_CHART_H
#define SHADCN_QT_CHART_H

#include <QtWidgets/QFrame>

#include <QtCore/QList>
#include <QtCore/QStringList>

namespace shadcn_qt {

/// A painted line or bar chart with reference lines and a legend.
class ShadcnChart : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString chartType READ chartType WRITE setChartType)
    Q_PROPERTY(QString chartValues READ chartValues WRITE setChartValues)

public:
    explicit ShadcnChart(QWidget* parent = nullptr);

    QString chartType() const { return m_chartType; }
    void setChartType(const QString& chartType);
    QString chartValues() const { return m_chartValues; }
    void setChartValues(const QString& values);

    QList<double> values() const { return m_values; }
    void setValues(const QList<double>& values);
    void addSeries(const QString& name, const QList<double>& values);
    void clearSeries();
    int seriesCount() const { return 1 + m_series.size(); }
    QString legendText() const;

    static QStringList supportedChartTypes();

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    struct Series {
        QString name;
        QList<double> values;
    };

    QRect plotRect() const;
    QList<double> allValues() const;
    void paintGrid(QPainter& painter, const QRect& rect, double low, double high);

    QString m_chartType = QStringLiteral("line");
    QString m_chartValues;
    QList<double> m_values;
    QList<Series> m_series;
};

}  // namespace shadcn_qt

#endif  // SHADCN_QT_CHART_H
