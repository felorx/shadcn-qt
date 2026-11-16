#pragma once

#include <QLabel>
#include <QString>

class QWidget;

namespace shadcn_qt {

// Hover hint, mirroring ``shadcn_qt.widgets.overlays.Tooltip``. It is a
// Qt::ToolTip label so the platform keeps it above the window it belongs to.
class ShadcnTooltip : public QLabel {
    Q_OBJECT
public:
    explicit ShadcnTooltip(const QString& text = QStringLiteral("Tooltip"), QWidget* parent = nullptr);

    QPoint positionFor(QWidget* anchor) const;
    void showFor(QWidget* anchor, int duration = 2500);

    // Hands the text to the widget's own tooltip machinery, which is what a
    // caller usually wants inside a Designer form.
    void attachTo(QWidget* widget);
};

} // namespace shadcn_qt
