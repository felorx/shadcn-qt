#include "shadcn_qt/ShadcnSkeleton.h"

#include <QAbstractAnimation>
#include <QGraphicsOpacityEffect>
#include <QVariant>

using namespace shadcn_qt;

ShadcnSkeleton::ShadcnSkeleton(QWidget* parent)
    : QFrame(parent)
{
    setObjectName(QStringLiteral("shadcn-qt-skeleton"));
    setProperty("shadcn_qt_component", QStringLiteral("skeleton"));
    setMinimumHeight(16);

    auto* effect = new QGraphicsOpacityEffect(this);
    effect->setOpacity(1.0);
    setGraphicsEffect(effect);

    m_pulse.setDuration(1400);
    m_pulse.setLoopCount(-1);
    m_pulse.setKeyValueAt(0.0, 0.55);
    m_pulse.setKeyValueAt(0.5, 1.0);
    m_pulse.setKeyValueAt(1.0, 0.55);
    connect(&m_pulse, &QVariantAnimation::valueChanged, effect,
            [effect](const QVariant& value) { effect->setOpacity(value.toDouble()); });
    m_pulse.start();
}

bool ShadcnSkeleton::isPulsing() const
{
    return m_pulse.state() == QAbstractAnimation::Running;
}
