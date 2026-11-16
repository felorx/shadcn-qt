#include "shadcn_qt/ShadcnContextMenu.h"

#include <QtWidgets/QWidget>

namespace shadcn_qt {

ShadcnContextMenu::ShadcnContextMenu(QWidget* parent)
    : ShadcnDropdownMenu(QStringLiteral("Context menu"), parent)
{
    setComponentId(QStringLiteral("context-menu"));
}

void ShadcnContextMenu::attachTo(QWidget* widget)
{
    if (widget == nullptr) {
        return;
    }
    widget->setContextMenuPolicy(Qt::CustomContextMenu);
    QObject::connect(widget, &QWidget::customContextMenuRequested, widget,
                     [this, widget](const QPoint& point) {
                         popup(positionFor(widget, point));
                     });
}

QPoint ShadcnContextMenu::positionFor(QWidget* widget, const QPoint& localPosition) const
{
    if (widget == nullptr) {
        return localPosition;
    }
    return widget->mapToGlobal(localPosition);
}

} // namespace shadcn_qt
