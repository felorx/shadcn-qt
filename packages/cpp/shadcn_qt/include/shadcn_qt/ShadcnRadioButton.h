#pragma once

#include <QRadioButton>

namespace shadcn_qt {

// Radio button that mirrors ``shadcn_qt.widgets.controls.RadioButton``. Like
// the check box it leans on the shared style sheet for its indicator.
class ShadcnRadioButton : public QRadioButton {
    Q_OBJECT
public:
    explicit ShadcnRadioButton(const QString& text = QString(),
                               QWidget* parent = nullptr);
};

} // namespace shadcn_qt
