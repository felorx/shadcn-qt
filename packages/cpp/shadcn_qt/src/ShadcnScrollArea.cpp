#include "shadcn_qt/ShadcnScrollArea.h"

using namespace shadcn_qt;

ShadcnScrollArea::ShadcnScrollArea(QWidget* parent)
    : QScrollArea(parent)
{
    setObjectName(QStringLiteral("shadcn-qt-scroll-area"));
    setProperty("shadcn_qt_component", QStringLiteral("scroll-area"));
    setWidgetResizable(true);
    setFrameShape(QFrame::NoFrame);
}
