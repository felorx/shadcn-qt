#include "shadcn_qt/ShadcnButtonGroup.h"

#include <QBoxLayout>
#include <QStyle>
#include <QWidget>

#include "ComponentStyle_p.h"

using namespace shadcn_qt;

namespace {

// A single child keeps all four corners, the first and last keep their outer
// edge, and anything in between stays square on both sides.
QString positionFor(int index, int count)
{
    if (count <= 1) {
        return QStringLiteral("only");
    }
    if (index == 0) {
        return QStringLiteral("first");
    }
    if (index == count - 1) {
        return QStringLiteral("last");
    }
    return QStringLiteral("middle");
}

} // namespace

ShadcnButtonGroup::ShadcnButtonGroup(QWidget* parent)
    : QFrame(parent)
    , m_layout(new QHBoxLayout(this))
{
    setObjectName(QStringLiteral("shadcn-qt-button-group"));
    setProperty("shadcn_qt_component", QStringLiteral("button-group"));
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
    m_layout->addStretch(1);
}

void ShadcnButtonGroup::addButton(QWidget* button)
{
    if (!button) {
        return;
    }
    if (button->parentWidget() != this) {
        button->setParent(this);
    }
    m_buttons.append(button);
    m_layout->insertWidget(m_layout->count() - 1, button);
    syncPositions();
}

QList<QWidget*> ShadcnButtonGroup::buttons() const
{
    return m_buttons;
}

void ShadcnButtonGroup::clearButtons()
{
    for (QWidget* button : m_buttons) {
        m_layout->removeWidget(button);
        button->deleteLater();
    }
    m_buttons.clear();
}

void ShadcnButtonGroup::syncPositions()
{
    for (int index = 0; index < m_buttons.size(); ++index) {
        QWidget* button = m_buttons.at(index);
        button->setProperty("groupPosition", positionFor(index, m_buttons.size()));
        detail::refreshStyle(button);
    }
}
