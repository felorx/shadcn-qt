#include "shadcn_qt/ShadcnHoverCard.h"

#include <QEvent>
#include <QTimer>

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnHoverCard::ShadcnHoverCard(QWidget* parent)
    : ShadcnPopover(parent)
{
    setComponentId(QStringLiteral("hover-card"));
}

void ShadcnHoverCard::attachTo(QWidget* widget)
{
    if (m_anchor != nullptr) {
        m_anchor->removeEventFilter(this);
    }
    m_anchor = widget;
    if (m_anchor != nullptr) {
        m_anchor->installEventFilter(this);
    }
}

bool ShadcnHoverCard::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_anchor) {
        if (event->type() == QEvent::Enter) {
            showAt(m_anchor);
        } else if (event->type() == QEvent::Leave) {
            QTimer::singleShot(120, this, &QWidget::hide);
        }
    }
    return ShadcnPopover::eventFilter(watched, event);
}

} // namespace shadcn_qt
