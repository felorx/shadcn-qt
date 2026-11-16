// Copyright (c) 2026 Shadcn-Qt contributors
// SPDX-License-Identifier: GPL-3.0-only OR LicenseRef-Shadcn-Qt-Commercial

#include "shadcn_qt/ShadcnChart.h"

#include <QtCore/QStringList>
#include <QtGui/QPainter>
#include <QtGui/QPainterPath>

#include <algorithm>

#include "ComponentStyle_p.h"

namespace shadcn_qt {

namespace {

QList<double> parseValues(const QString& text)
{
    QList<double> values;
    for (const QString& part : text.split(QLatin1Char(','), Qt::SkipEmptyParts)) {
        bool ok = false;
        const double value = part.trimmed().toDouble(&ok);
        if (ok) {
            values.append(value);
        }
    }
    return values;
}

}  // namespace

ShadcnChart::ShadcnChart(QWidget* parent)
    : QFrame(parent)
{
    detail::tagComponent(this, QStringLiteral("chart"), QStringLiteral("shadcn-qt-chart"));
    setMinimumSize(160, 120);
}

QStringList ShadcnChart::supportedChartTypes()
{
    return {QStringLiteral("line"), QStringLiteral("bar")};
}

void ShadcnChart::setChartType(const QString& chartType)
{
    detail::setChoiceProperty(this, "chartType", m_chartType, chartType, {"line", "bar"});
}

void ShadcnChart::setChartValues(const QString& values)
{
    m_chartValues = values;
    setValues(parseValues(values));
}

void ShadcnChart::setValues(const QList<double>& values)
{
    m_values = values;
    update();
}

void ShadcnChart::addSeries(const QString& name, const QList<double>& values)
{
    m_series.append(Series{name, values});
    update();
}

void ShadcnChart::clearSeries()
{
    m_series.clear();
    update();
}

QString ShadcnChart::legendText() const
{
    QStringList names;
    names.append(m_series.isEmpty() ? QStringLiteral("Series 1") : QStringLiteral("Series 1"));
    for (int index = 0; index < m_series.size(); ++index) {
        names.append(m_series.at(index).name.isEmpty()
                         ? QStringLiteral("Series %1").arg(index + 2)
                         : m_series.at(index).name);
    }
    return names.join(QStringLiteral("  "));
}

QList<double> ShadcnChart::allValues() const
{
    QList<double> values = m_values;
    for (const Series& series : m_series) {
        values.append(series.values);
    }
    return values;
}

QRect ShadcnChart::plotRect() const
{
    QRect rect = contentsRect().adjusted(38, 12, -12, -24);
    if (seriesCount() > 1) {
        rect.setTop(rect.top() + 20);
    }
    return rect;
}

void ShadcnChart::paintGrid(QPainter& painter, const QRect& rect, double low, double high)
{
    QPen pen(detail::semanticColor(this, QStringLiteral("mutedForeground")));
    pen.setWidthF(1.0);
    QColor faded = pen.color();
    faded.setAlpha(64);
    pen.setColor(faded);
    painter.setPen(pen);

    const int steps = 2;
    for (int step = 0; step <= steps; ++step) {
        const double ratio = static_cast<double>(step) / steps;
        const int y = rect.bottom() - static_cast<int>(rect.height() * ratio);
        painter.drawLine(rect.left(), y, rect.right(), y);
        const double value = low + (high - low) * ratio;
        painter.setPen(palette().color(QPalette::PlaceholderText));
        painter.drawText(0, y - 8, rect.left() - 6, 16, Qt::AlignRight | Qt::AlignVCenter,
                         QString::number(value, 'g', 3));
        painter.setPen(pen);
    }
}

void ShadcnChart::paintEvent(QPaintEvent* event)
{
    QFrame::paintEvent(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const QRect plot = plotRect();
    if (plot.width() <= 0 || plot.height() <= 0) {
        return;
    }

    const QList<double> all = allValues();
    if (all.isEmpty()) {
        painter.setPen(palette().color(QPalette::PlaceholderText));
        painter.drawText(rect(), Qt::AlignCenter, QStringLiteral("No data"));
        return;
    }

    double low = *std::min_element(all.begin(), all.end());
    double high = *std::max_element(all.begin(), all.end());
    if (high == low) {
        high = low + 1.0;
    }

    paintGrid(painter, plot, low, high);

    const QColor primary = detail::semanticColor(this, QStringLiteral("primary"));
    auto yFor = [&](double value) {
        return plot.bottom() - static_cast<int>((value - low) / (high - low) * plot.height());
    };

    if (seriesCount() > 1) {
        painter.setPen(palette().color(QPalette::Text));
        painter.drawText(plot.left(), 4, plot.width(), 16, Qt::AlignLeft | Qt::AlignVCenter,
                         legendText());
    }

    if (m_chartType == QLatin1String("bar")) {
        const int slotCount = static_cast<int>(all.size());
        const double slotWidth = static_cast<double>(plot.width()) / std::max(1, slotCount);
        int slot = 0;
        for (double value : m_values) {
            const int left = plot.left() + static_cast<int>(slot * slotWidth) + 4;
            const int width = std::max(2, static_cast<int>(slotWidth) - 8);
            painter.fillRect(QRect(left, yFor(value), width, plot.bottom() - yFor(value)), primary);
            ++slot;
        }
    } else {
        painter.setPen(QPen(primary, 2));
        QPainterPath path;
        for (int index = 0; index < m_values.size(); ++index) {
            const double x = m_values.size() == 1
                                 ? plot.left() + plot.width() / 2.0
                                 : plot.left() + plot.width() * index / (m_values.size() - 1.0);
            const QPointF point(x, yFor(m_values.at(index)));
            if (index == 0) {
                path.moveTo(point);
            } else {
                path.lineTo(point);
            }
        }
        painter.drawPath(path);
    }
}

}  // namespace shadcn_qt
