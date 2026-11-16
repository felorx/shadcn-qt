#pragma once

#include <QLabel>
#include <QString>

namespace shadcn_qt {

// Keyboard-cap hint, mirroring ``shadcn_qt.widgets.display.Kbd``.
class ShadcnKbd : public QLabel {
    Q_OBJECT
public:
    explicit ShadcnKbd(const QString& text = QStringLiteral("Ctrl+K"),
                       QWidget* parent = nullptr);
};

} // namespace shadcn_qt
