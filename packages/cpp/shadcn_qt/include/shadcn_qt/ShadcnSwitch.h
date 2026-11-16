#pragma once

#include <QCheckBox>
#include <QString>

class QVariantAnimation;

namespace shadcn_qt {

// Pill-shaped toggle mirroring ``shadcn_qt.widgets.controls.Switch``. The thumb
// slides on a short eased animation instead of snapping, so the control reads as
// a switch rather than a checkbox with a skin.
class ShadcnSwitch : public QCheckBox {
    Q_OBJECT
public:
    explicit ShadcnSwitch(const QString& text = QString(),
                          QWidget* parent = nullptr);

    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void animateThumb(bool checked);

    qreal m_thumbPosition;
    QVariantAnimation* m_animation;
};

} // namespace shadcn_qt
