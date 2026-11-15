#pragma once

#include <QProgressBar>

namespace shadcn_qt {

// Eight-pixel progress track with the value label hidden, matching the Python
// ``Progress`` widget. Mirrors ``shadcn_qt.widgets.controls.Progress``.
class ShadcnProgress : public QProgressBar {
    Q_OBJECT
public:
    explicit ShadcnProgress(QWidget* parent = nullptr);
};

} // namespace shadcn_qt
