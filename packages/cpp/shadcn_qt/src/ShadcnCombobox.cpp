#include "shadcn_qt/ShadcnCombobox.h"

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnCombobox::ShadcnCombobox(QWidget* parent)
    : QComboBox(parent)
{
    detail::tagComponent(this, QStringLiteral("combobox"), QStringLiteral("shadcn-qt-combobox"));
    setEditable(true);
    setInsertPolicy(QComboBox::NoInsert);
    setFixedHeight(36);
}

void ShadcnCombobox::setOptions(const QStringList& options)
{
    clear();
    addItems(options);
}

} // namespace shadcn_qt
