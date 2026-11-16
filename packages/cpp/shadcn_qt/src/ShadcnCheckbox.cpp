#include "shadcn_qt/ShadcnCheckbox.h"

using namespace shadcn_qt;

ShadcnCheckbox::ShadcnCheckbox(const QString& text, QWidget* parent)
    : QCheckBox(text, parent)
{
    setObjectName(QStringLiteral("shadcn-qt-checkbox"));
    setProperty("shadcn_qt_component", QStringLiteral("checkbox"));
    setMouseTracking(true);
}
