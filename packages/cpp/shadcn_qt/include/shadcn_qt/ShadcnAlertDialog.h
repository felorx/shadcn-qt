#pragma once

#include "shadcn_qt/ShadcnDialog.h"

namespace shadcn_qt {

class ShadcnPushButton;

// Destructive confirmation dialog, mirroring
// ``shadcn_qt.widgets.overlays.AlertDialog``. The close affordance is hidden so
// the two footer buttons are the only ways out.
class ShadcnAlertDialog : public ShadcnDialog {
    Q_OBJECT
public:
    explicit ShadcnAlertDialog(QWidget* parent = nullptr,
                               const QString& title = QStringLiteral("Are you sure?"),
                               const QString& description = QStringLiteral("This action cannot be undone."));

    ShadcnPushButton* cancelButton() const;
    ShadcnPushButton* confirmButton() const;

signals:
    void confirmed();
    void cancelled();

private:
    ShadcnPushButton* m_cancelButton;
    ShadcnPushButton* m_confirmButton;
};

} // namespace shadcn_qt
