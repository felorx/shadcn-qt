#include "shadcn_qt/ShadcnEmpty.h"

#include <QBoxLayout>
#include <QWidget>

#include "shadcn_qt/ShadcnLabel.h"

using namespace shadcn_qt;

ShadcnEmpty::ShadcnEmpty(QWidget* parent)
    : QFrame(parent)
    , m_title(new ShadcnLabel(QStringLiteral("No results"), this))
    , m_description(
          new ShadcnLabel(QStringLiteral("There is nothing here yet."), this))
    , m_actionContainer(new QWidget(this))
    , m_actionLayout(new QHBoxLayout(m_actionContainer))
{
    setObjectName(QStringLiteral("shadcn-qt-empty"));
    setProperty("shadcn_qt_component", QStringLiteral("empty"));

    m_title->setVariant(QStringLiteral("large"));
    m_description->setVariant(QStringLiteral("muted"));
    m_actionLayout->setContentsMargins(0, 0, 0, 0);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(8);
    layout->setAlignment(Qt::AlignCenter);
    layout->addStretch(1);
    layout->addWidget(m_title, 0, Qt::AlignCenter);
    layout->addWidget(m_description, 0, Qt::AlignCenter);
    layout->addWidget(m_actionContainer, 0, Qt::AlignCenter);
    layout->addStretch(1);
}

void ShadcnEmpty::setTitle(const QString& title)
{
    m_title->setText(title);
}

QString ShadcnEmpty::title() const
{
    return m_title->text();
}

void ShadcnEmpty::setDescription(const QString& description)
{
    m_description->setText(description);
}

QString ShadcnEmpty::description() const
{
    return m_description->text();
}

ShadcnLabel* ShadcnEmpty::titleLabel() const
{
    return m_title;
}

ShadcnLabel* ShadcnEmpty::descriptionLabel() const
{
    return m_description;
}

void ShadcnEmpty::setAction(QWidget* widget)
{
    if (widget) {
        m_actionLayout->addWidget(widget);
    }
}
