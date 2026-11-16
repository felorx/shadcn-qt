#include "shadcn_qt/ShadcnTextArea.h"

#include "ComponentStyle_p.h"

using namespace shadcn_qt;

ShadcnTextArea::ShadcnTextArea(QWidget* parent)
    : QPlainTextEdit(parent)
{
    setObjectName(QStringLiteral("shadcn-qt-textarea"));
    setProperty("shadcn_qt_component", QStringLiteral("textarea"));
    setMinimumHeight(60);
}

bool ShadcnTextArea::isInvalid() const
{
    return m_invalid;
}

void ShadcnTextArea::setInvalid(bool invalid)
{
    if (m_invalid == invalid) {
        return;
    }
    m_invalid = invalid;
    detail::refreshStyle(this);
}
