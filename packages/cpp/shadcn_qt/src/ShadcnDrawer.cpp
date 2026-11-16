#include "shadcn_qt/ShadcnDrawer.h"

namespace shadcn_qt {

ShadcnDrawer::ShadcnDrawer(QWidget* parent, const QString& title, const QString& description)
    : ShadcnSheet(parent, QStringLiteral("bottom"), title, description)
{
    setComponentId(QStringLiteral("drawer"));
}

} // namespace shadcn_qt
