#include "shadcn_qt/ShadcnSonner.h"

#include <QVBoxLayout>

#include "ComponentStyle_p.h"
#include "shadcn_qt/ShadcnToast.h"

namespace shadcn_qt {

ShadcnSonner::ShadcnSonner(QWidget* parent)
    : QFrame(parent)
{
    detail::tagComponent(this, QStringLiteral("sonner"), QStringLiteral("shadcn-qt-sonner"));
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(8);
    m_layout->addStretch(1);
}

ShadcnToast* ShadcnSonner::toast(const QString& title,
                                 const QString& description,
                                 const QString& variant,
                                 int duration)
{
    auto* item = new ShadcnToast(this, title, description, duration);
    item->setVariant(variant);
    m_layout->insertWidget(m_layout->count() - 1, item);
    connect(item, &ShadcnToast::closed, item, &QObject::deleteLater);
    item->showToast();
    return item;
}

QVBoxLayout* ShadcnSonner::contentLayout() const
{
    return m_layout;
}

} // namespace shadcn_qt
