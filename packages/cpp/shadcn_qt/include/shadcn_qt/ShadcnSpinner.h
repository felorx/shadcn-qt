#pragma once

#include <QProgressBar>

namespace shadcn_qt {

// Indeterminate 16x16 spinner, mirroring ``shadcn_qt.widgets.display.Spinner``.
// A QProgressBar keeps the range semantics; painting happens here because the
// stylesheet cannot animate an arc.
class ShadcnSpinner : public QProgressBar {
    Q_OBJECT
public:
    explicit ShadcnSpinner(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    int m_angle;
};

} // namespace shadcn_qt
