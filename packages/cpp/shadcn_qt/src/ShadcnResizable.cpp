#include "shadcn_qt/ShadcnResizable.h"

using namespace shadcn_qt;

ShadcnResizable::ShadcnResizable(QWidget* parent)
    : QSplitter(Qt::Horizontal, parent)
{
    setObjectName(QStringLiteral("shadcn-qt-resizable"));
    setProperty("shadcn_qt_component", QStringLiteral("resizable"));
    setChildrenCollapsible(false);
}
