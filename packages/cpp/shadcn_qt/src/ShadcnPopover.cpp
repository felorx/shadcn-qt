#include "shadcn_qt/ShadcnPopover.h"

#include "ComponentStyle_p.h"

#include <QtCore/QPoint>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

namespace shadcn_qt {

ShadcnPopover::ShadcnPopover(QWidget* parent)
    : QFrame(parent, Qt::Popup)
{
    detail::tagComponent(this, QStringLiteral("popover"), QStringLiteral("shadcn-qt-popover"));
    setMinimumWidth(288);
    setFrameShape(QFrame::NoFrame);
    m_contentLayout = new QVBoxLayout(this);
    m_contentLayout->setContentsMargins(16, 16, 16, 16);
    m_contentLayout->setSpacing(8);
}

void ShadcnPopover::addWidget(QWidget* widget)
{
    if (widget != nullptr) {
        m_contentLayout->addWidget(widget);
    }
}

QVBoxLayout* ShadcnPopover::contentLayout() const
{
    return m_contentLayout;
}

QPoint ShadcnPopover::positionFor(QWidget* anchor) const
{
    if (anchor == nullptr) {
        return QPoint(0, 0);
    }
    return anchor->mapToGlobal(QPoint(0, anchor->height() + 6));
}

void ShadcnPopover::showAt(QWidget* anchor)
{
    adjustSize();
    move(positionFor(anchor));
    show();
    raise();
}

void ShadcnPopover::setComponentId(const QString& component)
{
    setProperty("shadcn_qt_component", component);
    setObjectName(QStringLiteral("shadcn-qt-") + component);
    detail::refreshStyle(this);
}

} // namespace shadcn_qt
