#pragma once

#include <QFrame>
#include <QHash>
#include <QList>
#include <QString>
#include <QVector>

class QButtonGroup;
class QHBoxLayout;

namespace shadcn_qt {

class ShadcnToggle;

// Row of adjacent toggles sharing one selection, mirroring
// ``shadcn_qt.widgets.forms.ToggleGroup``. Every segment is rendered in the
// outline variant and stamped with ``groupPosition`` so only the outer edges of
// the row stay rounded.
class ShadcnToggleGroup : public QFrame {
    Q_OBJECT
    Q_PROPERTY(bool exclusive READ isExclusive WRITE setExclusive)
public:
    explicit ShadcnToggleGroup(QWidget* parent = nullptr);

    ShadcnToggle* addItem(const QString& value, const QString& text = QString());
    QString value() const;
    void setValue(const QString& value);

    bool isExclusive() const;
    void setExclusive(bool exclusive);
    bool exclusive() const { return isExclusive(); }

signals:
    void valueChanged(const QString& value);

private:
    void syncPositions();

    QVector<QString> m_order;
    QHash<QString, ShadcnToggle*> m_buttons;
    QHBoxLayout* m_layout;
    QButtonGroup* m_group;
};

} // namespace shadcn_qt
