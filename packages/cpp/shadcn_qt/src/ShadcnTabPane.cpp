#include "shadcn_qt/ShadcnTabPane.h"

using namespace shadcn_qt;

ShadcnTabPane::ShadcnTabPane(QWidget* parent)
    : QTabWidget(parent)
{
    setObjectName(QStringLiteral("shadcn-qt-tab-pane"));
    setProperty("shadcn_qt_component", QStringLiteral("tab-pane"));
    setDocumentMode(true);
}
