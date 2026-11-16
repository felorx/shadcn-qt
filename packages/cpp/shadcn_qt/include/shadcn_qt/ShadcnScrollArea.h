#pragma once

#include <QScrollArea>

namespace shadcn_qt {

// Frameless scroll area with a resizable viewport, mirroring
// ``shadcn_qt.widgets.composites.ScrollArea``.
class ShadcnScrollArea : public QScrollArea {
    Q_OBJECT
public:
    explicit ShadcnScrollArea(QWidget* parent = nullptr);
};

} // namespace shadcn_qt
