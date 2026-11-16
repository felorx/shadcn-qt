#include "shadcn_qt/ShadcnTypography.h"

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnTypography::ShadcnTypography(const QString& text, QWidget* parent)
    : QLabel(text, parent)
    , m_level(QStringLiteral("p"))
{
    detail::tagComponent(this, QStringLiteral("typography"), QStringLiteral("shadcn-qt-typography"));
    setWordWrap(true);
    refreshStyle();
}

QStringList ShadcnTypography::supportedLevels()
{
    return {QStringLiteral("h1"),  QStringLiteral("h2"),       QStringLiteral("h3"),
            QStringLiteral("h4"),  QStringLiteral("p"),        QStringLiteral("blockquote"),
            QStringLiteral("code"), QStringLiteral("lead"),    QStringLiteral("large"),
            QStringLiteral("small"), QStringLiteral("muted")};
}

QString ShadcnTypography::level() const
{
    return m_level;
}

void ShadcnTypography::setLevel(const QString& level)
{
    if (!supportedLevels().contains(level)) {
        qWarning("level must be one of h1, h2, h3, h4, p, blockquote, code, lead, large, small, muted");
        return;
    }
    m_level = level;
    refreshStyle();
}

void ShadcnTypography::refreshStyle()
{
    detail::refreshStyle(this);
}

} // namespace shadcn_qt
