#pragma once

#include <QFrame>

namespace shadcn_qt {

// Keeps its height derived from its current width, mirroring
// ``shadcn_qt.widgets.composites.AspectRatio``. Layouts honour the height-for-
// width hint, and resizeEvent pins the height so a plain QWidget child fills the
// box without extra layout plumbing.
class ShadcnAspectRatio : public QFrame {
    Q_OBJECT
    Q_PROPERTY(double ratio READ ratio WRITE setRatio)
public:
    explicit ShadcnAspectRatio(QWidget* parent = nullptr, double ratio = 16.0 / 9.0);

    double ratio() const;
    void setRatio(double ratio);

    bool hasHeightForWidth() const override;
    int heightForWidth(int width) const override;

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    void syncHeight(int width);
    double m_ratio;
};

} // namespace shadcn_qt
