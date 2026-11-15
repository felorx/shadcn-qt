#pragma once

#include <QFrame>
#include <QString>
#include <QStringList>

namespace shadcn_qt {

// One-pixel rule between blocks of content, horizontal by default.
// Mirrors ``shadcn_qt.widgets.controls.Separator``.
class ShadcnSeparator : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString orientation READ orientation WRITE setOrientation)
public:
    explicit ShadcnSeparator(QWidget* parent = nullptr);

    static QStringList supportedOrientations();

    void setOrientation(const QString& orientation);
    QString orientation() const;

private:
    QString m_orientation;
};

} // namespace shadcn_qt
