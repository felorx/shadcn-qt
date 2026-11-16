#include "shadcn_qt/ShadcnSelect.h"

using namespace shadcn_qt;

ShadcnSelect::ShadcnSelect(QWidget* parent)
    : QComboBox(parent)
{
    setObjectName(QStringLiteral("shadcn-qt-select"));
    setProperty("shadcn_qt_component", QStringLiteral("select"));
}
