#pragma once

#include <QFrame>
#include <QString>
#include <QStringList>

namespace shadcn_qt {

// Callout frame for inline messages: default and destructive.
// Mirrors ``shadcn_qt.widgets.controls.Alert``.
class ShadcnAlert : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString variant READ variant WRITE setVariant)
public:
    explicit ShadcnAlert(QWidget* parent = nullptr);

    static QStringList supportedVariants();

    void setVariant(const QString& variant);
    QString variant() const;

private:
    QString m_variant;
};

} // namespace shadcn_qt
