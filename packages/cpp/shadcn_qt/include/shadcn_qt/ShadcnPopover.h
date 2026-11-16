#pragma once

#include <QFrame>
#include <QPoint>

class QVBoxLayout;
class QWidget;

namespace shadcn_qt {

// Floating panel, mirroring ``shadcn_qt.widgets.overlays.Popover``. It is a
// Qt::Popup frame, so clicking outside dismisses it the way the Python build
// expects, and ``showAt`` anchors it under a widget.
class ShadcnPopover : public QFrame {
    Q_OBJECT
public:
    explicit ShadcnPopover(QWidget* parent = nullptr);

    void addWidget(QWidget* widget);
    QVBoxLayout* contentLayout() const;

    // Where the panel lands for a given anchor. Kept separate from showAt so the
    // placement can be checked without opening a grab window.
    QPoint positionFor(QWidget* anchor) const;

    void showAt(QWidget* anchor);

    void setComponentId(const QString& component);

private:
    QVBoxLayout* m_contentLayout;
};

} // namespace shadcn_qt
