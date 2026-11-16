#ifndef SHADCN_QT_MENUBAR_H
#define SHADCN_QT_MENUBAR_H

#include <QtWidgets/QMenuBar>

namespace shadcn_qt {

class ShadcnMenubar : public QMenuBar {
    Q_OBJECT

public:
    explicit ShadcnMenubar(QWidget* parent = nullptr);

    QMenu* addMenu(const QString& title);
    QAction* addItem(const QString& menuTitle, const QString& text);
};

} // namespace shadcn_qt

#endif
