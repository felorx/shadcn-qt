#include "shadcn_qt/ShadcnAccordion.h"

#include <QtCore/QEvent>
#include <QtWidgets/QAbstractButton>
#include <QtGui/QKeyEvent>
#include <QtWidgets/QVBoxLayout>

#include "shadcn_qt/ShadcnCollapsible.h"
#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnAccordion::ShadcnAccordion(QWidget* parent, bool exclusive)
    : QFrame(parent), m_exclusive(exclusive)
{
    detail::tagComponent(this, QStringLiteral("accordion"), QStringLiteral("shadcn-qt-accordion"));
    setAccessibleName(QStringLiteral("Accordion"));
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(1);
    m_layout->addStretch(1);
}

ShadcnCollapsible* ShadcnAccordion::addItem(QWidget* content, const QString& title)
{
    auto* item = new ShadcnCollapsible(title, this);
    if (content != nullptr) {
        item->contentLayout()->addWidget(content);
    }
    item->setExpanded(m_items.isEmpty());
    connect(item, &ShadcnCollapsible::expandedChanged, this, [this, item](bool expanded) {
        if (!expanded) {
            return;
        }
        if (m_exclusive) {
            for (ShadcnCollapsible* other : m_items) {
                if (other != item) {
                    other->setExpanded(false);
                }
            }
        }
        emit currentChanged(m_items.indexOf(item));
    });
    item->trigger()->installEventFilter(this);
    item->trigger()->setFocusPolicy(Qt::StrongFocus);
    m_items.append(item);
    m_layout->insertWidget(m_layout->count() - 1, item);
    const int sections = m_items.size();
    setAccessibleDescription(sections == 1 ? QStringLiteral("1 section")
                                           : QStringLiteral("%1 sections").arg(sections));
    return item;
}

QVector<ShadcnCollapsible*> ShadcnAccordion::items() const
{
    return m_items;
}

int ShadcnAccordion::count() const
{
    return m_items.size();
}

int ShadcnAccordion::currentIndex() const
{
    for (int index = 0; index < m_items.size(); ++index) {
        if (m_items.at(index)->isExpanded()) {
            return index;
        }
    }
    return -1;
}

void ShadcnAccordion::setCurrentIndex(int index)
{
    if (index < 0 || index >= m_items.size()) {
        return;
    }
    m_items.at(index)->setExpanded(true);
}

bool ShadcnAccordion::isExclusive() const
{
    return m_exclusive;
}

void ShadcnAccordion::setExclusive(bool exclusive)
{
    m_exclusive = exclusive;
}

void ShadcnAccordion::focusTrigger(int index)
{
    if (m_items.isEmpty()) {
        return;
    }
    const int safe = qBound(0, index, static_cast<int>(m_items.size()) - 1);
    m_items.at(safe)->trigger()->setFocus(Qt::TabFocusReason);
}

bool ShadcnAccordion::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() != QEvent::KeyPress) {
        return QFrame::eventFilter(watched, event);
    }
    auto* key = static_cast<QKeyEvent*>(event);
    int index = -1;
    for (int position = 0; position < m_items.size(); ++position) {
        if (static_cast<QObject*>(m_items.at(position)->trigger()) == watched) {
            index = position;
            break;
        }
    }
    if (index < 0) {
        return QFrame::eventFilter(watched, event);
    }
    switch (key->key()) {
    case Qt::Key_Down:
        focusTrigger(index + 1);
        return true;
    case Qt::Key_Up:
        focusTrigger(index - 1);
        return true;
    case Qt::Key_Home:
        focusTrigger(0);
        return true;
    case Qt::Key_End:
        focusTrigger(m_items.size() - 1);
        return true;
    default:
        return QFrame::eventFilter(watched, event);
    }
}

}  // namespace shadcn_qt
