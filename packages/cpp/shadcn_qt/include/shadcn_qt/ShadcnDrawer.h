#pragma once

#include "shadcn_qt/ShadcnSheet.h"

namespace shadcn_qt {

// Bottom sheet, mirroring ``shadcn_qt.widgets.overlays.Drawer``.
class ShadcnDrawer : public ShadcnSheet {
    Q_OBJECT
public:
    explicit ShadcnDrawer(QWidget* parent = nullptr,
                          const QString& title = QStringLiteral("Drawer"),
                          const QString& description = QString());
};

} // namespace shadcn_qt
