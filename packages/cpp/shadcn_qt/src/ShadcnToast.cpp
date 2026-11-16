#include "shadcn_qt/ShadcnToast.h"

#include <QtCore/QTimer>
#include <QtCore/QVariantAnimation>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>

#include "shadcn_qt/ShadcnLabel.h"
#include "shadcn_qt/ShadcnPushButton.h"

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnToast::ShadcnToast(QWidget* parent, const QString& title, const QString& description,
                         int duration)
    : QFrame(parent)
    , m_duration(qMax(0, duration))
{
    detail::tagComponent(this, QStringLiteral("toast"), QStringLiteral("shadcn-qt-toast"));
    setMinimumWidth(320);
    setMaximumWidth(420);

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(14, 12, 10, 12);

    auto* content = new QWidget(this);
    auto* contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(0, 0, 0, 0);

    m_titleLabel = new ShadcnLabel(title, content);
    m_titleLabel->setVariant(QStringLiteral("small"));
    m_descriptionLabel = new ShadcnLabel(description, content);
    m_descriptionLabel->setVariant(QStringLiteral("muted"));
    m_descriptionLabel->setVisible(!description.isEmpty());
    contentLayout->addWidget(m_titleLabel);
    contentLayout->addWidget(m_descriptionLabel);

    m_closeButton = new ShadcnPushButton(QString(), this);
    m_closeButton->setVariant(QStringLiteral("ghost"));
    m_closeButton->setShadcnSize(QStringLiteral("icon"));
    m_closeButton->setText(QStringLiteral("x"));
    m_closeButton->setAccessibleName(QStringLiteral("Close"));
    QObject::connect(m_closeButton, &QPushButton::clicked, this, &ShadcnToast::closeToast);

    layout->addWidget(content, 1);
    layout->addWidget(m_closeButton);

    setVariant(QStringLiteral("default"));
}

QStringList ShadcnToast::supportedVariants()
{
    return {QStringLiteral("default"), QStringLiteral("success"), QStringLiteral("destructive"),
            QStringLiteral("warning")};
}

void ShadcnToast::setVariant(const QString& variant)
{
    if (!supportedVariants().contains(variant)) {
        qWarning("unsupported toast variant %s", qPrintable(variant));
        return;
    }
    m_variant = variant;
    detail::refreshStyle(this);
}

void ShadcnToast::setDurationMs(int duration)
{
    m_duration = qMax(0, duration);
}

QString ShadcnToast::title() const
{
    return m_titleLabel != nullptr ? m_titleLabel->text() : QString();
}

void ShadcnToast::setTitle(const QString& title)
{
    if (m_titleLabel != nullptr) {
        m_titleLabel->setText(title);
    }
}

QString ShadcnToast::description() const
{
    return m_descriptionLabel != nullptr ? m_descriptionLabel->text() : QString();
}

void ShadcnToast::setDescription(const QString& description)
{
    if (m_descriptionLabel == nullptr) {
        return;
    }
    m_descriptionLabel->setText(description);
    m_descriptionLabel->setVisible(!description.isEmpty());
}

void ShadcnToast::animateHeight(int from, int to, int duration)
{
    if (m_animation != nullptr) {
        m_animation->stop();
        m_animation->deleteLater();
    }
    auto* animation = new QVariantAnimation(this);
    animation->setDuration(duration);
    animation->setStartValue(from);
    animation->setEndValue(to);
    QObject::connect(animation, &QVariantAnimation::valueChanged, this, [this](const QVariant& value) {
        setMaximumHeight(value.toInt());
    });
    m_animation = animation;
    animation->start();
}

void ShadcnToast::showToast()
{
    m_closing = false;
    adjustSize();
    const int target = qMax(56, sizeHint().height());
    setMaximumHeight(0);
    show();
    animateHeight(0, target, 180);
    QObject::connect(m_animation, &QVariantAnimation::finished, this, [this]() {
        setMaximumHeight(QWIDGETSIZE_MAX);
    }, Qt::SingleShotConnection);
    if (m_duration > 0) {
        QTimer::singleShot(m_duration, this, &ShadcnToast::closeToast);
    }
}

void ShadcnToast::closeToast()
{
    if (m_closing) {
        return;
    }
    m_closing = true;
    const int start = qMax(1, height());
    animateHeight(start, 0, 150);
    QObject::connect(m_animation, &QVariantAnimation::finished, this, [this]() {
        hide();
        emit closed();
    }, Qt::SingleShotConnection);
}

} // namespace shadcn_qt
