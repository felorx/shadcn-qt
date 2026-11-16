#pragma once

#include <QFrame>
#include <QList>
#include <QPair>
#include <QString>
#include <QStringList>

class QHBoxLayout;

namespace shadcn_qt {

// Trail of link buttons separated by a muted glyph, mirroring
// ``shadcn_qt.widgets.navigation.Breadcrumb``. Each crumb carries the value it
// reports through ``activated`` so a page key does not have to match its label.
class ShadcnBreadcrumb : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString separator READ separator WRITE setSeparator)
public:
    explicit ShadcnBreadcrumb(QWidget* parent = nullptr);

    void setTexts(const QStringList& labels);
    void setItems(const QList<QPair<QString, QString>>& items);
    void addItem(const QString& label, const QString& value = QString());
    int count() const;

    QString separator() const;
    void setSeparator(const QString& separator);

signals:
    void activated(const QString& value);

private:
    void rebuild();

    QList<QPair<QString, QString>> m_items;
    QString m_separator;
    QHBoxLayout* m_layout;
};

} // namespace shadcn_qt
