#include "shadcn_qt/ShadcnTooltip.h"

#include "ComponentStyle_p.h"

#include <QtCore/QPoint>
#include <QtCore/QTimer>
#include <QtWidgets/QWidget>

namespace shadcn_qt {

ShadcnTooltip::ShadcnTooltip(const QString& text, QWidget* parent)
    : QLabel(text, parent, Qt::ToolTip)
{
    detail::tagComponent(this, QStringLiteral("tooltip"), QStringLiteral("shadcn-qt-tooltip"));
    setMargin(0);
}

QPoint ShadcnTooltip::positionFor(QWidget* anchor) const
{
    if (anchor == nullptr) {
        return QPoint(0, 0);
    }
    return anchor->mapToGlobal(QPoint(0, anchor->height() + 4));
}

void ShadcnTooltip::showFor(QWidget* anchor, int duration)
{
    adjustSize();
    move(positionFor(anchor));
    show();
    if (duration > 0) {
        QTimer::singleShot(duration, this, &QWidget::hide);
    }
}

void ShadcnTooltip::attachTo(QWidget* widget)
{
    if (widget != nullptr) {
        widget->setToolTip(text());
    }
}

} // namespace shadcn_qt
