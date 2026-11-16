#include "shadcn_qt/ShadcnInputGroup.h"

#include <QBoxLayout>
#include <QEvent>
#include <QVariant>

#include "ComponentStyle_p.h"
#include "shadcn_qt/ShadcnInput.h"
#include "shadcn_qt/ShadcnLabel.h"

using namespace shadcn_qt;

ShadcnInputGroup::ShadcnInputGroup(QWidget* parent)
    : QFrame(parent)
    , m_layout(new QHBoxLayout(this))
    , m_prefix(new ShadcnLabel(QString(), this))
    , m_input(new ShadcnInput(this))
    , m_suffix(new ShadcnLabel(QString(), this))
{
    setObjectName(QStringLiteral("shadcn-qt-input-group"));
    setProperty("shadcn_qt_component", QStringLiteral("input-group"));

    m_layout->setContentsMargins(8, 0, 8, 0);
    m_layout->setSpacing(6);

    m_prefix->setVariant(QStringLiteral("muted"));
    m_suffix->setVariant(QStringLiteral("muted"));
    m_input->installEventFilter(this);

    m_layout->addWidget(m_prefix);
    m_layout->addWidget(m_input, 1);
    m_layout->addWidget(m_suffix);

    setFixedHeight(36);
}

ShadcnInput* ShadcnInputGroup::input() const
{
    return m_input;
}

ShadcnLabel* ShadcnInputGroup::prefixLabel() const
{
    return m_prefix;
}

ShadcnLabel* ShadcnInputGroup::suffixLabel() const
{
    return m_suffix;
}

QString ShadcnInputGroup::prefix() const
{
    return m_prefix->text();
}

void ShadcnInputGroup::setPrefix(const QString& prefix)
{
    m_prefix->setText(prefix);
}

QString ShadcnInputGroup::suffix() const
{
    return m_suffix->text();
}

void ShadcnInputGroup::setSuffix(const QString& suffix)
{
    m_suffix->setText(suffix);
}

bool ShadcnInputGroup::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_input) {
        if (event->type() == QEvent::FocusIn) {
            setProperty("focused", true);
            detail::refreshStyle(this);
        } else if (event->type() == QEvent::FocusOut) {
            setProperty("focused", false);
            detail::refreshStyle(this);
        }
    }
    return QFrame::eventFilter(watched, event);
}
