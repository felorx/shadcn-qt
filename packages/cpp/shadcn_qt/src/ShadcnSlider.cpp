#include "shadcn_qt/ShadcnSlider.h"

using namespace shadcn_qt;

ShadcnSlider::ShadcnSlider(QWidget* parent)
    : QSlider(Qt::Horizontal, parent)
{
    setObjectName(QStringLiteral("shadcn-qt-slider"));
    setProperty("shadcn_qt_component", QStringLiteral("slider"));
    setMinimumHeight(20);
}
