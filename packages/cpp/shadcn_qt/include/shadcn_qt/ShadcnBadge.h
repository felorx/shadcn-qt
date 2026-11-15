#pragma once

#include <QLabel>
#include <QString>
#include <QStringList>

namespace shadcn_qt {

// Compact status pill: default, secondary, outline, and destructive.
// Mirrors ``shadcn_qt.widgets.controls.Badge``.
class ShadcnBadge : public QLabel {
    Q_OBJECT
    Q_PROPERTY(QString variant READ variant WRITE setVariant)
public:
    explicit ShadcnBadge(const QString& text = QStringLiteral("Badge"),
                         QWidget* parent = nullptr);

    static QStringList supportedVariants();

    void setVariant(const QString& variant);
    QString variant() const;

private:
    QString m_variant;
};

} // namespace shadcn_qt
