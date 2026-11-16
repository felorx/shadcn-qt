#include "shadcn_qt/ShadcnDialog.h"

#include "ComponentStyle_p.h"
#include "shadcn_qt/ShadcnLabel.h"
#include "shadcn_qt/ShadcnPushButton.h"

#include <QtGui/QResizeEvent>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QVBoxLayout>

namespace shadcn_qt {

ShadcnDialog::ShadcnDialog(QWidget* parent, const QString& title, const QString& description)
    : QDialog(parent)
    , m_title(title)
    , m_description(description)
{
    detail::tagComponent(this, QStringLiteral("dialog"), QStringLiteral("shadcn-qt-dialog"));
    setWindowFlag(Qt::FramelessWindowHint, true);
    setModal(true);
    setMinimumWidth(360);
    setWindowTitle(title);

    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(24, 24, 24, 24);
    outer->setSpacing(12);

    auto* titleLabel = new ShadcnLabel(title, this);
    titleLabel->setVariant(QStringLiteral("large"));
    titleLabel->setObjectName(QStringLiteral("shadcn-qt-dialog-title"));

    auto* descriptionLabel = new ShadcnLabel(description, this);
    descriptionLabel->setVariant(QStringLiteral("muted"));
    descriptionLabel->setWordWrap(true);
    descriptionLabel->setObjectName(QStringLiteral("shadcn-qt-dialog-description"));
    descriptionLabel->setVisible(!description.isEmpty());

    m_content = new QWidget(this);
    m_contentLayout = new QVBoxLayout(m_content);
    m_contentLayout->setContentsMargins(0, 4, 0, 4);

    m_footer = new QWidget(this);
    m_footerLayout = new QHBoxLayout(m_footer);
    m_footerLayout->setContentsMargins(0, 0, 0, 0);
    m_footerLayout->setSpacing(8);
    m_footerLayout->addStretch(1);

    outer->addWidget(titleLabel);
    outer->addWidget(descriptionLabel);
    outer->addWidget(m_content, 1);
    outer->addWidget(m_footer);

    m_closeButton = new ShadcnPushButton(QStringLiteral("×"), this);
    m_closeButton->setVariant(QStringLiteral("ghost"));
    m_closeButton->setShadcnSize(QStringLiteral("icon"));
    m_closeButton->setFixedSize(32, 32);
    m_closeButton->setAccessibleName(QStringLiteral("Close"));
    connect(m_closeButton, &QAbstractButton::clicked, this, &QDialog::reject);
}

QString ShadcnDialog::title() const
{
    return m_title;
}

void ShadcnDialog::setTitle(const QString& title)
{
    m_title = title;
    setWindowTitle(title);
    if (auto* label = findChild<ShadcnLabel*>(QStringLiteral("shadcn-qt-dialog-title"))) {
        label->setText(title);
    }
}

QString ShadcnDialog::description() const
{
    return m_description;
}

void ShadcnDialog::setDescription(const QString& description)
{
    m_description = description;
    if (auto* label = findChild<ShadcnLabel*>(QStringLiteral("shadcn-qt-dialog-description"))) {
        label->setText(description);
        label->setVisible(!description.isEmpty());
    }
}

void ShadcnDialog::addWidget(QWidget* widget)
{
    if (widget != nullptr) {
        m_contentLayout->addWidget(widget);
    }
}

void ShadcnDialog::addAction(QWidget* action)
{
    if (action != nullptr) {
        m_footerLayout->addWidget(action);
    }
}

QWidget* ShadcnDialog::content() const
{
    return m_content;
}

QVBoxLayout* ShadcnDialog::contentLayout() const
{
    return m_contentLayout;
}

QHBoxLayout* ShadcnDialog::footerLayout() const
{
    return m_footerLayout;
}

ShadcnPushButton* ShadcnDialog::closeButton() const
{
    return m_closeButton;
}

void ShadcnDialog::setComponentId(const QString& component)
{
    setProperty("shadcn_qt_component", component);
    setObjectName(QStringLiteral("shadcn-qt-") + component);
    detail::refreshStyle(this);
}

void ShadcnDialog::resizeEvent(QResizeEvent* event)
{
    m_closeButton->move(width() - m_closeButton->width() - 8, 8);
    m_closeButton->raise();
    QDialog::resizeEvent(event);
}

} // namespace shadcn_qt
