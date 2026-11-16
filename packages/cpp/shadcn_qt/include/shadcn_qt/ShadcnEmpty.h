#pragma once

#include <QFrame>
#include <QString>

class QHBoxLayout;

namespace shadcn_qt {

class ShadcnLabel;

// Centred title, description, and optional action slot, mirroring
// ``shadcn_qt.widgets.display.Empty``.
class ShadcnEmpty : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(QString description READ description WRITE setDescription)
public:
    explicit ShadcnEmpty(QWidget* parent = nullptr);

    void setTitle(const QString& title);
    QString title() const;
    void setDescription(const QString& description);
    QString description() const;

    ShadcnLabel* titleLabel() const;
    ShadcnLabel* descriptionLabel() const;
    void setAction(QWidget* widget);

private:
    ShadcnLabel* m_title;
    ShadcnLabel* m_description;
    QWidget* m_actionContainer;
    QHBoxLayout* m_actionLayout;
};

} // namespace shadcn_qt
