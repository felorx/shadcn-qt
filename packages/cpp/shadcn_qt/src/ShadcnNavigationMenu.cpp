#include "shadcn_qt/ShadcnNavigationMenu.h"

#include <QHBoxLayout>

#include "ComponentStyle_p.h"
#include "shadcn_qt/ShadcnPushButton.h"

namespace shadcn_qt {

ShadcnNavigationMenu::ShadcnNavigationMenu(QWidget* parent)
    : QFrame(parent)
{
    detail::tagComponent(this,
                         QStringLiteral("navigation-menu"),
                         QStringLiteral("shadcn-qt-navigation-menu"));
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(4);
    m_layout->addStretch(1);
}

ShadcnPushButton* ShadcnNavigationMenu::addItem(const QString& text, const QString& value)
{
    auto* button = new ShadcnPushButton(text, this);
    button->setVariant(QStringLiteral("ghost"));
    button->setShadcnSize(QStringLiteral("sm"));
    const QString key = value.isEmpty() ? text : value;
    connect(button, &QPushButton::clicked, this, [this, key]() { emit activated(key); });
    m_layout->insertWidget(m_layout->count() - 1, button);
    return button;
}

QList<ShadcnPushButton*> ShadcnNavigationMenu::items() const
{
    QList<ShadcnPushButton*> found;
    for (ShadcnPushButton* button : findChildren<ShadcnPushButton*>()) {
        if (button->parentWidget() == this) {
            found.append(button);
        }
    }
    return found;
}

QHBoxLayout* ShadcnNavigationMenu::contentLayout() const
{
    return m_layout;
}

} // namespace shadcn_qt
