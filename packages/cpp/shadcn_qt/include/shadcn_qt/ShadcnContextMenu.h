#ifndef SHADCN_QT_CONTEXT_MENU_H
#define SHADCN_QT_CONTEXT_MENU_H

#include "shadcn_qt/ShadcnDropdownMenu.h"

namespace shadcn_qt {

class ShadcnContextMenu : public ShadcnDropdownMenu {
    Q_OBJECT

public:
    explicit ShadcnContextMenu(QWidget* parent = nullptr);

    // Opens the menu at the cursor whenever the widget asks for a context menu.
    void attachTo(QWidget* widget);
    QPoint positionFor(QWidget* widget, const QPoint& localPosition) const;
};

} // namespace shadcn_qt

#endif
