#include "shadcn_qt/ShadcnAlertDialog.h"

#include "shadcn_qt/ShadcnPushButton.h"

namespace shadcn_qt {

ShadcnAlertDialog::ShadcnAlertDialog(QWidget* parent, const QString& title, const QString& description)
    : ShadcnDialog(parent, title, description)
    , m_cancelButton(new ShadcnPushButton(QStringLiteral("Cancel"), this))
    , m_confirmButton(new ShadcnPushButton(QStringLiteral("Continue"), this))
{
    setComponentId(QStringLiteral("alert-dialog"));
    closeButton()->hide();

    m_cancelButton->setVariant(QStringLiteral("outline"));
    m_confirmButton->setVariant(QStringLiteral("destructive"));
    addAction(m_cancelButton);
    addAction(m_confirmButton);

    connect(m_cancelButton, &QAbstractButton::clicked, this, [this]() {
        emit cancelled();
        reject();
    });
    connect(m_confirmButton, &QAbstractButton::clicked, this, [this]() {
        emit confirmed();
        accept();
    });
}

ShadcnPushButton* ShadcnAlertDialog::cancelButton() const
{
    return m_cancelButton;
}

ShadcnPushButton* ShadcnAlertDialog::confirmButton() const
{
    return m_confirmButton;
}

} // namespace shadcn_qt
