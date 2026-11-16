#include "shadcn_qt/ShadcnTabs.h"

using namespace shadcn_qt;

ShadcnTabs::ShadcnTabs(QWidget* parent)
    : QTabWidget(parent)
{
    setObjectName(QStringLiteral("shadcn-qt-tabs"));
    setProperty("shadcn_qt_component", QStringLiteral("tabs"));
}
