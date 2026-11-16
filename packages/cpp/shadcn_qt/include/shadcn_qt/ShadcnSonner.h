#pragma once

#include <QFrame>

class QVBoxLayout;
class QWidget;

namespace shadcn_qt {

class ShadcnToast;

// Stack of toasts pinned to a corner, mirroring
// ``shadcn_qt.widgets.overlays.Sonner``. The newest toast is inserted above the
// trailing stretch, so the stack grows upward.
class ShadcnSonner : public QFrame {
    Q_OBJECT
public:
    explicit ShadcnSonner(QWidget* parent = nullptr);

    ShadcnToast* toast(const QString& title,
                       const QString& description = QString(),
                       const QString& variant = QStringLiteral("default"),
                       int duration = 4000);

    QVBoxLayout* contentLayout() const;

private:
    QVBoxLayout* m_layout;
};

} // namespace shadcn_qt
