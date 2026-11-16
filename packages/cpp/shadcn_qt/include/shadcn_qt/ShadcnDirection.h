#pragma once

#include <QFrame>
#include <QString>

class QVBoxLayout;

namespace shadcn_qt {

// Applies left-to-right or right-to-left layout direction to its children,
// mirroring ``shadcn_qt.widgets.composites.Direction``.
class ShadcnDirection : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString direction READ direction WRITE setDirection)
public:
    explicit ShadcnDirection(const QString& direction = QStringLiteral("ltr"),
                             QWidget* parent = nullptr);

    QString direction() const;
    void setDirection(const QString& direction);

    void addWidget(QWidget* widget);
    QVBoxLayout* contentLayout() const;

private:
    QString m_direction;
    QVBoxLayout* m_layout;
};

} // namespace shadcn_qt
