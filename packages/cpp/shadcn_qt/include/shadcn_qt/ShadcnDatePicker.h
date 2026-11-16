#pragma once

#include <QDateEdit>

namespace shadcn_qt {

// Date edit with a calendar popup and the input height, mirroring
// ``shadcn_qt.widgets.forms.DatePicker``.
class ShadcnDatePicker : public QDateEdit {
    Q_OBJECT
public:
    explicit ShadcnDatePicker(QWidget* parent = nullptr);
};

} // namespace shadcn_qt
