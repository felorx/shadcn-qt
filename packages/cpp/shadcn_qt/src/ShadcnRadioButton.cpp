#include "shadcn_qt/ShadcnRadioButton.h"

using namespace shadcn_qt;

ShadcnRadioButton::ShadcnRadioButton(const QString& text, QWidget* parent)
    : QRadioButton(text, parent)
{
    setObjectName(QStringLiteral("shadcn-qt-radio"));
    setProperty("shadcn_qt_component", QStringLiteral("radio"));
    setMouseTracking(true);
}
