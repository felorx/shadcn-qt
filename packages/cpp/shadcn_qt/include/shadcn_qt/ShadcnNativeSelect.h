#pragma once

#include <QComboBox>

namespace shadcn_qt {

// Combo box sized like a native select control, mirroring
// ``shadcn_qt.widgets.forms.NativeSelect``.
class ShadcnNativeSelect : public QComboBox {
    Q_OBJECT
public:
    explicit ShadcnNativeSelect(QWidget* parent = nullptr);
};

} // namespace shadcn_qt
