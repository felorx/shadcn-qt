#include "shadcn_qt/ShadcnAspectRatio.h"

#include <QResizeEvent>

using namespace shadcn_qt;

ShadcnAspectRatio::ShadcnAspectRatio(QWidget* parent, double ratio)
    : QFrame(parent)
    , m_ratio(16.0 / 9.0)
{
    setObjectName(QStringLiteral("shadcn-qt-aspect-ratio"));
    setProperty("shadcn_qt_component", QStringLiteral("aspect-ratio"));

    QSizePolicy policy = sizePolicy();
    policy.setHeightForWidth(true);
    setSizePolicy(policy);

    setRatio(ratio);
}

double ShadcnAspectRatio::ratio() const
{
    return m_ratio;
}

void ShadcnAspectRatio::setRatio(double ratio)
{
    if (ratio <= 0.0) {
        qWarning("ratio must be greater than zero");
        return;
    }
    m_ratio = ratio;
    // Layouts consult heightForWidth(); pinning the height here would freeze a
    // 640x480 default geometry before the widget is ever laid out.
    if (isVisible()) {
        syncHeight(width());
    }
    updateGeometry();
}

bool ShadcnAspectRatio::hasHeightForWidth() const
{
    return true;
}

int ShadcnAspectRatio::heightForWidth(int width) const
{
    return qMax(1, qRound(width / m_ratio));
}

void ShadcnAspectRatio::resizeEvent(QResizeEvent* event)
{
    QFrame::resizeEvent(event);
    syncHeight(event->size().width());
}

void ShadcnAspectRatio::syncHeight(int width)
{
    if (width <= 0) {
        return;
    }
    const int target = heightForWidth(width);
    if (minimumHeight() != target || maximumHeight() != target) {
        setFixedHeight(target);
    }
}
