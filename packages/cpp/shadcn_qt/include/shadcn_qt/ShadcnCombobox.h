#pragma once

#include <QComboBox>
#include <QStringList>

namespace shadcn_qt {

// Editable combo box with the shadcn chrome, mirroring
// ``shadcn_qt.widgets.forms.Combobox``. Typing filters nothing by itself; the
// popup just stays open the way the Python build leaves it.
class ShadcnCombobox : public QComboBox {
    Q_OBJECT
public:
    explicit ShadcnCombobox(QWidget* parent = nullptr);

    void setOptions(const QStringList& options);
};

} // namespace shadcn_qt
