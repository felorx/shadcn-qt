#pragma once

#include "shadcn_qt/ShadcnDialog.h"

namespace shadcn_qt {

// Edge-anchored dialog, mirroring ``shadcn_qt.widgets.overlays.Sheet``. The
// geometry is derived from the parent on show, so a Designer form only has to
// set ``side``.
class ShadcnSheet : public ShadcnDialog {
    Q_OBJECT
    Q_PROPERTY(QString side READ side WRITE setSide)
public:
    explicit ShadcnSheet(QWidget* parent = nullptr,
                         const QString& side = QStringLiteral("right"),
                         const QString& title = QStringLiteral("Sheet"),
                         const QString& description = QString());

    static QStringList supportedSides();

    QString side() const;
    void setSide(const QString& side);

    // Exposed for callers and tests: the geometry a sheet wants for its parent.
    QRect geometryFor(QWidget* anchor) const;

protected:
    void showEvent(QShowEvent* event) override;

private:
    QString m_side;
};

} // namespace shadcn_qt
