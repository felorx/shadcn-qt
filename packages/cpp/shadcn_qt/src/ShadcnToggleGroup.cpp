#include "shadcn_qt/ShadcnToggleGroup.h"

#include <QBoxLayout>
#include <QButtonGroup>

#include "ComponentStyle_p.h"
#include "shadcn_qt/ShadcnToggle.h"

using namespace shadcn_qt;

namespace {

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

ShadcnToggleGroup::ShadcnToggleGroup(QWidget* parent)
    : QFrame(parent)
    , m_layout(new QHBoxLayout(this))
    , m_group(new QButtonGroup(this))
{
    setObjectName(QStringLiteral("shadcn-qt-toggle-group"));
    setProperty("shadcn_qt_component", QStringLiteral("toggle-group"));
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
    m_layout->addStretch(1);
    m_group->setExclusive(true);
}

ShadcnToggle* ShadcnToggleGroup::addItem(const QString& value, const QString& text)
{
    auto* button = new ShadcnToggle(text.isEmpty() ? value : text, this);
    button->setVariant(QStringLiteral("outline"));
    if (m_buttons.contains(value)) {
        m_order.removeAll(value);
    }
    m_order.append(value);
    m_buttons.insert(value, button);
    m_group->addButton(button);
    m_layout->insertWidget(m_layout->count() - 1, button);
    connect(button, &QToolButton::toggled, this, [this, value](bool checked) {
        if (checked) {
            emit valueChanged(value);
        }
    });
    syncPositions();
    return button;
}

void ShadcnToggleGroup::syncPositions()
{
    for (int index = 0; index < m_order.size(); ++index) {
        if (ShadcnToggle* button = m_buttons.value(m_order.at(index))) {
            button->setProperty("groupPosition", positionFor(index, m_order.size()));
            detail::refreshStyle(button);
        }
    }
}

QString ShadcnToggleGroup::value() const
{
    for (const QString& key : m_order) {
        if (ShadcnToggle* button = m_buttons.value(key)) {
            if (button->isChecked()) {
                return key;
            }
        }
    }
    return QString();
}

void ShadcnToggleGroup::setValue(const QString& value)
{
    if (ShadcnToggle* button = m_buttons.value(value)) {
        button->setChecked(true);
    }
}

bool ShadcnToggleGroup::isExclusive() const
{
    return m_group->exclusive();
}

void ShadcnToggleGroup::setExclusive(bool exclusive)
{
    m_group->setExclusive(exclusive);
}
