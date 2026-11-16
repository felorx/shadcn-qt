#pragma once

#include <QPointer>

#include "shadcn_qt/ShadcnPopover.h"

namespace shadcn_qt {

// Popover that opens while the pointer rests on an anchor, mirroring
// ``shadcn_qt.widgets.overlays.HoverCard``.
class ShadcnHoverCard : public ShadcnPopover {
    Q_OBJECT
public:
    explicit ShadcnHoverCard(QWidget* parent = nullptr);

    // Watches the anchor for enter and leave events. Attaching a second widget
    // releases the first one.
    void attachTo(QWidget* widget);
    QWidget* anchor() const { return m_anchor; }

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    QPointer<QWidget> m_anchor;
};

} // namespace shadcn_qt
