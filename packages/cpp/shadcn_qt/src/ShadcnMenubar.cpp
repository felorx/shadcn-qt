#include "shadcn_qt/ShadcnMenubar.h"

#include <QtWidgets/QMenu>

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnMenubar::ShadcnMenubar(QWidget* parent)
    : QMenuBar(parent)
{
    detail::tagComponent(this, QStringLiteral("menubar"), QStringLiteral("shadcn-qt-menubar"));
}

QMenu* ShadcnMenubar::addMenu(const QString& title)
{
    QMenu* menu = QMenuBar::addMenu(title);
    detail::tagComponent(menu, QStringLiteral("dropdown-menu"),
                         QStringLiteral("shadcn-qt-dropdown-menu"));
    return menu;
}

QAction* ShadcnMenubar::addItem(const QString& menuTitle, const QString& text)
{
    QMenu* menu = findChild<QMenu*>(QString(), Qt::FindDirectChildrenOnly);
    for (QAction* action : actions()) {
        if (action->text() == menuTitle && action->menu() != nullptr) {
            menu = action->menu();
            break;
        }
    }
    if (menu == nullptr) {
        menu = addMenu(menuTitle);
    }
    return menu->addAction(text);
}

} // namespace shadcn_qt
