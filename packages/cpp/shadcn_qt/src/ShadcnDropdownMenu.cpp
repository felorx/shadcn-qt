#include "shadcn_qt/ShadcnDropdownMenu.h"

#include <QtCore/QMetaObject>
#include <QtGui/QScreen>
#include <QtWidgets/QWidget>

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnDropdownMenu::ShadcnDropdownMenu(const QString& title, QWidget* parent)
    : QMenu(title, parent)
{
    setComponentId(QStringLiteral("dropdown-menu"));
}

void ShadcnDropdownMenu::setComponentId(const QString& component)
{
    detail::tagComponent(this, component, QStringLiteral("shadcn-qt-") + component);
}

QAction* ShadcnDropdownMenu::addItem(const QString& text)
{
    return addAction(text);
}

QAction* ShadcnDropdownMenu::addItem(const QString& text, QObject* receiver, const char* member)
{
    QAction* action = addAction(text);
    if (receiver != nullptr && member != nullptr) {
        QObject::connect(action, SIGNAL(triggered()), receiver, member);
    }
    return action;
}

QPoint ShadcnDropdownMenu::positionFor(QWidget* anchor) const
{
    if (anchor == nullptr) {
        return QPoint(0, 0);
    }
    return anchor->mapToGlobal(QPoint(0, anchor->height()));
}

void ShadcnDropdownMenu::showAt(QWidget* anchor)
{
    popup(positionFor(anchor));
}

} // namespace shadcn_qt
