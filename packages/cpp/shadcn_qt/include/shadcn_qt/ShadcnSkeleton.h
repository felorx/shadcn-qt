#pragma once

#include <QFrame>
#include <QVariantAnimation>

namespace shadcn_qt {

// Placeholder block that pulses between 55% and full opacity while content
// loads. Mirrors ``shadcn_qt.widgets.display.Skeleton``.
class ShadcnSkeleton : public QFrame {
    Q_OBJECT
public:
    explicit ShadcnSkeleton(QWidget* parent = nullptr);

    bool isPulsing() const;

private:
    QVariantAnimation m_pulse;
};

} // namespace shadcn_qt
