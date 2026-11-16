#pragma once

#include <QTabWidget>

namespace shadcn_qt {

// Tab container that mirrors ``shadcn_qt.widgets.controls.Tabs``. The tab bar
// geometry, the selected underline, and the page frame come from the shared
// style sheet, so the class only tags itself.
class ShadcnTabs : public QTabWidget {
    Q_OBJECT
public:
    explicit ShadcnTabs(QWidget* parent = nullptr);
};

} // namespace shadcn_qt
