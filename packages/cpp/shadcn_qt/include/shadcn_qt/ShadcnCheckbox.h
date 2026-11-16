#pragma once

#include <QCheckBox>

namespace shadcn_qt {

// Check box that mirrors ``shadcn_qt.widgets.controls.Checkbox``. The indicator
// geometry and the hover states come from the shared style sheet.
class ShadcnCheckbox : public QCheckBox {
    Q_OBJECT
public:
    explicit ShadcnCheckbox(const QString& text = QString(),
                            QWidget* parent = nullptr);
};

} // namespace shadcn_qt
