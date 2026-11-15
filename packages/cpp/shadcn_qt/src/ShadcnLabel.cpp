#include "shadcn_qt/ShadcnLabel.h"

#include "ComponentStyle_p.h"

using namespace shadcn_qt;

ShadcnLabel::ShadcnLabel(const QString& text, QWidget* parent)
    : QLabel(text, parent)
    , m_variant(QStringLiteral("default"))
{
    setObjectName(QStringLiteral("shadcn-qt-label"));
    setProperty("shadcn_qt_component", QStringLiteral("label"));
}

QStringList ShadcnLabel::supportedVariants()
{
    return {QStringLiteral("default"), QStringLiteral("muted"), QStringLiteral("lead"),
            QStringLiteral("large"), QStringLiteral("small"), QStringLiteral("destructive")};
}

void ShadcnLabel::setVariant(const QString& variant)
{
    detail::setChoiceProperty(this, "variant", m_variant, variant,
                              {"default", "muted", "lead", "large", "small", "destructive"});
}

QString ShadcnLabel::variant() const
{
    return m_variant;
}
