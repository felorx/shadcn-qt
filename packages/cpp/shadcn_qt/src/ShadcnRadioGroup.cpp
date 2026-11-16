#include "shadcn_qt/ShadcnRadioGroup.h"

#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QVBoxLayout>

#include "shadcn_qt/ShadcnRadioButton.h"
#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnRadioGroup::ShadcnRadioGroup(QWidget* parent)
    : QGroupBox(parent)
{
    detail::tagComponent(this, QStringLiteral("radio-group"), QStringLiteral("shadcn-qt-radio-group"));
    m_group = new QButtonGroup(this);
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
}

ShadcnRadioButton* ShadcnRadioGroup::addOption(const QString& value, const QString& label)
{
    auto* button = new ShadcnRadioButton(label.isEmpty() ? value : label, this);
    m_group->addButton(button);
    m_buttons.insert(value, button);
    m_order.append(value);
    m_layout->addWidget(button);
    connect(button, &QAbstractButton::toggled, this, [this, value](bool checked) {
        if (checked) {
            emit valueChanged(value);
        }
    });
    return button;
}

QString ShadcnRadioGroup::value() const
{
    for (const QString& key : m_order) {
        if (m_buttons.value(key)->isChecked()) {
            return key;
        }
    }
    return QString();
}

void ShadcnRadioGroup::setValue(const QString& value)
{
    ShadcnRadioButton* button = m_buttons.value(value, nullptr);
    if (button != nullptr) {
        button->setChecked(true);
    }
}

int ShadcnRadioGroup::count() const
{
    return m_order.size();
}

}  // namespace shadcn_qt
