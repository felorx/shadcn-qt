#pragma once

#include <QFrame>
#include <QString>

class QAbstractButton;
class QVBoxLayout;

namespace shadcn_qt {

// A single expandable section, mirroring
// ``shadcn_qt.widgets.composites.Collapsible``. The trigger is a ghost button
// with a chevron drawn by the widget, so the state stays readable without icons.
class ShadcnCollapsible : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(bool expanded READ isExpanded WRITE setExpanded)
public:
    explicit ShadcnCollapsible(const QString& title = QStringLiteral("Collapsible"),
                               QWidget* parent = nullptr);

    QString title() const;
    void setTitle(const QString& title);

    bool isExpanded() const;
    void setExpanded(bool expanded);

    QAbstractButton* trigger() const;
    QWidget* content() const;
    QVBoxLayout* contentLayout() const;

signals:
    void expandedChanged(bool expanded);

private:
    void syncTrigger();

    QString m_title;
    bool m_expanded;
    QAbstractButton* m_trigger;
    QWidget* m_content;
    QVBoxLayout* m_layout;
    QVBoxLayout* m_contentLayout;
};

} // namespace shadcn_qt
