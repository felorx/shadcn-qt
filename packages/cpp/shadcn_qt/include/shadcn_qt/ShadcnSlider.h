#pragma once

#include <QSlider>

namespace shadcn_qt {

// Horizontal slider that mirrors ``shadcn_qt.widgets.controls.Slider``: the
// groove, sub-page, and handle are styled by the shared style sheet, and the
// widget reserves the same 20 pixel height so rows line up with the Python
// widgets.
class ShadcnSlider : public QSlider {
    Q_OBJECT
public:
    explicit ShadcnSlider(QWidget* parent = nullptr);
};

} // namespace shadcn_qt
