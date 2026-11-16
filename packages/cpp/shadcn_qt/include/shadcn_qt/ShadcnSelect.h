#pragma once

#include <QComboBox>

namespace shadcn_qt {

// Dropdown that mirrors ``shadcn_qt.widgets.controls.Select``. The popup rows
// and the chevron come from the shared style sheet, so the class only tags
// itself and keeps the stock QComboBox behaviour.
class ShadcnSelect : public QComboBox {
    Q_OBJECT
public:
    explicit ShadcnSelect(QWidget* parent = nullptr);
};

} // namespace shadcn_qt
