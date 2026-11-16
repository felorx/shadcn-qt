#pragma once

#include <QSplitter>

namespace shadcn_qt {

// Horizontal splitter whose panes never collapse, mirroring
// ``shadcn_qt.widgets.composites.Resizable``.
class ShadcnResizable : public QSplitter {
    Q_OBJECT
public:
    explicit ShadcnResizable(QWidget* parent = nullptr);
};

} // namespace shadcn_qt
