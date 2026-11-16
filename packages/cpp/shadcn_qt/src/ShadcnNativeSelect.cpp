#include "shadcn_qt/ShadcnNativeSelect.h"

using namespace shadcn_qt;

ShadcnNativeSelect::ShadcnNativeSelect(QWidget* parent)
    : QComboBox(parent)
{
    setObjectName(QStringLiteral("shadcn-qt-native-select"));
    setProperty("shadcn_qt_component", QStringLiteral("native-select"));
    setFixedHeight(36);
}
