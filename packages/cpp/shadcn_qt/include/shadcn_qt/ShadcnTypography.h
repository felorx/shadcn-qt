#pragma once

#include <QLabel>
#include <QString>
#include <QStringList>

namespace shadcn_qt {

// Typography preset label, mirroring
// ``shadcn_qt.widgets.display.Typography``. The level picks the QSS variant, so
// one widget covers headings, body copy, quotes, and inline code.
class ShadcnTypography : public QLabel {
    Q_OBJECT
    Q_PROPERTY(QString level READ level WRITE setLevel)
public:
    explicit ShadcnTypography(const QString& text = QStringLiteral("Typography"), QWidget* parent = nullptr);

    static QStringList supportedLevels();

    QString level() const;
    void setLevel(const QString& level);

private:
    void refreshStyle();

    QString m_level;
};

} // namespace shadcn_qt
