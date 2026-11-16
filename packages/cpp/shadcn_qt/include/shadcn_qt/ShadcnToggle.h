#pragma once

#include <QToolButton>

namespace shadcn_qt {

// Checkable tool button that mirrors ``shadcn_qt.widgets.forms.Toggle``. Like
// the Python class it exposes the ``variant`` and ``shadcnSize`` choices, and
// keeps the pressed state in the button rather than in a separate property.
class ShadcnToggle : public QToolButton {
    Q_OBJECT
    Q_PROPERTY(QString variant READ variant WRITE setVariant)
    Q_PROPERTY(QString shadcnSize READ shadcnSize WRITE setShadcnSize)
public:
    explicit ShadcnToggle(const QString& text = QString(),
                          QWidget* parent = nullptr);

    static QStringList supportedVariants();
    static QStringList supportedSizes();

    QString variant() const;
    void setVariant(const QString& variant);

    QString shadcnSize() const;
    void setShadcnSize(const QString& size);

private:
    QString m_variant;
    QString m_size;
};

} // namespace shadcn_qt
