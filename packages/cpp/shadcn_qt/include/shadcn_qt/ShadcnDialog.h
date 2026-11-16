#pragma once

#include <QDialog>
#include <QString>

class QVBoxLayout;
class QHBoxLayout;

namespace shadcn_qt {

class ShadcnPushButton;

// Modal, frameless dialog with the title/description/content/footer skeleton of
// ``shadcn_qt.widgets.overlays.Dialog``. The close affordance is a ghost button
// so it keeps the same hit target as the Python build.
class ShadcnDialog : public QDialog {
    Q_OBJECT
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(QString description READ description WRITE setDescription)
public:
    explicit ShadcnDialog(QWidget* parent = nullptr,
                          const QString& title = QStringLiteral("Dialog"),
                          const QString& description = QString());

    QString title() const;
    void setTitle(const QString& title);

    QString description() const;
    void setDescription(const QString& description);

    void addWidget(QWidget* widget);
    void addAction(QWidget* action);

    QWidget* content() const;
    QVBoxLayout* contentLayout() const;
    QHBoxLayout* footerLayout() const;
    ShadcnPushButton* closeButton() const;

    // The component id is a property rather than a constant so subclasses
    // (alert dialog, sheet, drawer) can retag themselves after construction.
    void setComponentId(const QString& component);

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    QString m_title;
    QString m_description;
    QWidget* m_content;
    QVBoxLayout* m_contentLayout;
    QWidget* m_footer;
    QHBoxLayout* m_footerLayout;
    ShadcnPushButton* m_closeButton;
};

} // namespace shadcn_qt
