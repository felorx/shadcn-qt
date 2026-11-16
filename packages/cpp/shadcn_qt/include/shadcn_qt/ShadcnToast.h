#ifndef SHADCN_QT_TOAST_H
#define SHADCN_QT_TOAST_H

#include <QtWidgets/QFrame>

#include "shadcn_qt/ShadcnLabel.h"
#include "shadcn_qt/ShadcnPushButton.h"

class QVariantAnimation;

namespace shadcn_qt {

class ShadcnToast : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString variant READ variant WRITE setVariant)
    Q_PROPERTY(int durationMs READ durationMs WRITE setDurationMs)
    Q_PROPERTY(QString title READ title WRITE setTitle)
    Q_PROPERTY(QString description READ description WRITE setDescription)

public:
    explicit ShadcnToast(QWidget* parent = nullptr,
                         const QString& title = QStringLiteral("Notification"),
                         const QString& description = QString(),
                         int duration = 4000);

    static QStringList supportedVariants();

    QString variant() const { return m_variant; }
    void setVariant(const QString& variant);

    int durationMs() const { return m_duration; }
    void setDurationMs(int duration);

    QString title() const;
    void setTitle(const QString& title);
    QString description() const;
    void setDescription(const QString& description);

    ShadcnLabel* titleLabel() const { return m_titleLabel; }
    ShadcnLabel* descriptionLabel() const { return m_descriptionLabel; }
    ShadcnPushButton* closeButton() const { return m_closeButton; }

    void showToast();
    void closeToast();
    bool isClosing() const { return m_closing; }

signals:
    void closed();

private:
    void animateHeight(int from, int to, int duration);

    QString m_variant;
    int m_duration = 4000;
    bool m_closing = false;
    ShadcnLabel* m_titleLabel = nullptr;
    ShadcnLabel* m_descriptionLabel = nullptr;
    ShadcnPushButton* m_closeButton = nullptr;
    QVariantAnimation* m_animation = nullptr;
};

} // namespace shadcn_qt

#endif
