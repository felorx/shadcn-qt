#pragma once

#include <QTabWidget>

namespace shadcn_qt {

// Chrome-style tab container that mirrors ``shadcn_qt.widgets.controls.TabPane``.
// Document mode removes the outer page frame so the tab bar reads as a document
// strip, the same way the Python class configures its QTabWidget.
class ShadcnTabPane : public QTabWidget {
    Q_OBJECT
public:
    explicit ShadcnTabPane(QWidget* parent = nullptr);
};

} // namespace shadcn_qt
