#include "shadcn_qt/ShadcnAlert.h"

#include "ComponentStyle_p.h"

using namespace shadcn_qt;

ShadcnAlert::ShadcnAlert(QWidget* parent)
    : QFrame(parent)
    , m_variant(QStringLiteral("default"))
{
    setObjectName(QStringLiteral("shadcn-qt-alert"));
    setProperty("shadcn_qt_component", QStringLiteral("alert"));
}

QStringList ShadcnAlert::supportedVariants()
{
    return {QStringLiteral("default"), QStringLiteral("destructive")};
}

void ShadcnAlert::setVariant(const QString& variant)
{
    detail::setChoiceProperty(this, "variant", m_variant, variant,
                              {"default", "destructive"});
}

QString ShadcnAlert::variant() const
{
    return m_variant;
}
