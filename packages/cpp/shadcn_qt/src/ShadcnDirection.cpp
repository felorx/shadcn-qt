#include "shadcn_qt/ShadcnDirection.h"

#include <QVBoxLayout>

#include "ComponentStyle_p.h"

using namespace shadcn_qt;

ShadcnDirection::ShadcnDirection(const QString& direction, QWidget* parent)
    : QFrame(parent)
    , m_direction(QStringLiteral("ltr"))
    , m_layout(new QVBoxLayout(this))
{
    setObjectName(QStringLiteral("shadcn-qt-direction"));
    setProperty("shadcn_qt_component", QStringLiteral("direction"));
    m_layout->setContentsMargins(0, 0, 0, 0);
    setDirection(direction);
}

QString ShadcnDirection::direction() const
{
    return m_direction;
}

void ShadcnDirection::setDirection(const QString& direction)
{
    if (direction != QLatin1String("ltr") && direction != QLatin1String("rtl")) {
        qWarning("direction must be one of ltr, rtl");
        return;
    }
    m_direction = direction;
    setLayoutDirection(direction == QLatin1String("rtl") ? Qt::RightToLeft : Qt::LeftToRight);
    detail::refreshStyle(this);
}

void ShadcnDirection::addWidget(QWidget* widget)
{
    m_layout->addWidget(widget);
}

QVBoxLayout* ShadcnDirection::contentLayout() const
{
    return m_layout;
}
