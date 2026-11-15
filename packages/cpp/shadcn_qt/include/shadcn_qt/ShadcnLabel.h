#pragma once

#include <QLabel>
#include <QString>
#include <QStringList>

namespace shadcn_qt {

// Text label carrying the shadcn typography scale: default, muted, lead, large,
// small, and destructive. Mirrors ``shadcn_qt.widgets.controls.Label``.
class ShadcnLabel : public QLabel {
    Q_OBJECT
    Q_PROPERTY(QString variant READ variant WRITE setVariant)
public:
    explicit ShadcnLabel(const QString& text = QString(), QWidget* parent = nullptr);

    static QStringList supportedVariants();

    void setVariant(const QString& variant);
    QString variant() const;

private:
    QString m_variant;
};

} // namespace shadcn_qt
