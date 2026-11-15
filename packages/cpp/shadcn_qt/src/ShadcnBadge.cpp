#include "shadcn_qt/ShadcnBadge.h"

#include "ComponentStyle_p.h"

using namespace shadcn_qt;

ShadcnBadge::ShadcnBadge(const QString& text, QWidget* parent)
    : QLabel(text, parent)
    , m_variant(QStringLiteral("default"))
{
    setObjectName(QStringLiteral("shadcn-qt-badge"));
    setProperty("shadcn_qt_component", QStringLiteral("badge"));
}

QStringList ShadcnBadge::supportedVariants()
{
    return {QStringLiteral("default"), QStringLiteral("secondary"), QStringLiteral("outline"),
            QStringLiteral("destructive")};
}

void ShadcnBadge::setVariant(const QString& variant)
{
    detail::setChoiceProperty(
        this, "variant", m_variant, variant,
        {"default", "secondary", "outline", "destructive"});
}

QString ShadcnBadge::variant() const
{
    return m_variant;
}
