#ifndef SHADCN_QT_DROPDOWN_MENU_H
#define SHADCN_QT_DROPDOWN_MENU_H

#include <QtWidgets/QMenu>

class QWidget;

namespace shadcn_qt {

class ShadcnDropdownMenu : public QMenu {
    Q_OBJECT

public:
    explicit ShadcnDropdownMenu(const QString& title = QStringLiteral("Menu"),
                                QWidget* parent = nullptr);

    QAction* addItem(const QString& text);
    QAction* addItem(const QString& text, QObject* receiver, const char* member);

    // Opens the menu left-aligned directly below an anchor widget.
    void showAt(QWidget* anchor);
    QPoint positionFor(QWidget* anchor) const;

protected:
    void setComponentId(const QString& component);
};

} // namespace shadcn_qt

#endif
