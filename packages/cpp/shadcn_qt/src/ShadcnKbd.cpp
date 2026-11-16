#include "shadcn_qt/ShadcnKbd.h"

#include <QStringLiteral>

using namespace shadcn_qt;

ShadcnKbd::ShadcnKbd(const QString& text, QWidget* parent)
    : QLabel(text, parent)
{
    setObjectName(QStringLiteral("shadcn-qt-kbd"));
    setProperty("shadcn_qt_component", QStringLiteral("kbd"));
    setAlignment(Qt::AlignCenter);
}
