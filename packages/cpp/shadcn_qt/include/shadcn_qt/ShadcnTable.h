#pragma once

#include <QTableWidget>

namespace shadcn_qt {

// Borderless table with a 40 px header and row rhythm, mirroring
// ``shadcn_qt.widgets.display.Table``.
class ShadcnTable : public QTableWidget {
    Q_OBJECT
public:
    explicit ShadcnTable(QWidget* parent = nullptr);
};

} // namespace shadcn_qt
