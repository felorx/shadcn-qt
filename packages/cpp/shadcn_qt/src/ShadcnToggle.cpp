#include "shadcn_qt/ShadcnToggle.h"

#include <QHash>

#include "ComponentStyle_p.h"

using namespace shadcn_qt;

namespace {

int heightForSize(const QString& size)
{
    static const QHash<QString, int> heights{
        {QStringLiteral("default"), 36},
        {QStringLiteral("sm"), 32},
        {QStringLiteral("lg"), 40},
    };
    return heights.value(size, 36);
}

} // namespace

ShadcnToggle::ShadcnToggle(const QString& text, QWidget* parent)
    : QToolButton(parent)
    , m_variant(QStringLiteral("default"))
    , m_size(QStringLiteral("default"))
{
    setObjectName(QStringLiteral("shadcn-qt-toggle"));
    setProperty("shadcn_qt_component", QStringLiteral("toggle"));
    setProperty("variant", m_variant);
    setProperty("shadcnSize", m_size);
    setText(text);
    setCheckable(true);
    setFixedHeight(heightForSize(m_size));
}

QStringList ShadcnToggle::supportedVariants()
{
    return {QStringLiteral("default"), QStringLiteral("outline")};
}

QStringList ShadcnToggle::supportedSizes()
{
    return {QStringLiteral("default"), QStringLiteral("sm"), QStringLiteral("lg")};
}

QString ShadcnToggle::variant() const
{
    return m_variant;
}

void ShadcnToggle::setVariant(const QString& variant)
{
    detail::setChoiceProperty(this, "variant", m_variant, variant,
                              {"default", "outline"});
}

QString ShadcnToggle::shadcnSize() const
{
    return m_size;
}

void ShadcnToggle::setShadcnSize(const QString& size)
{
    if (detail::setChoiceProperty(this, "shadcnSize", m_size, size,
                                  {"default", "sm", "lg"})) {
        setFixedHeight(heightForSize(m_size));
    }
}
