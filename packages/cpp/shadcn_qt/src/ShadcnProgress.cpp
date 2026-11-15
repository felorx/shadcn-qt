#include "shadcn_qt/ShadcnProgress.h"

using namespace shadcn_qt;

ShadcnProgress::ShadcnProgress(QWidget* parent)
    : QProgressBar(parent)
{
    setObjectName(QStringLiteral("shadcn-qt-progress"));
    setProperty("shadcn_qt_component", QStringLiteral("progress"));
    setTextVisible(false);
    setFixedHeight(8);
}
