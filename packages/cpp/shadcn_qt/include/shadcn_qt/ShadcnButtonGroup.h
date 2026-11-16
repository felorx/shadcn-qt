#pragma once

#include <QFrame>

#include <QList>

class QHBoxLayout;

namespace shadcn_qt {

// Container that welds adjacent buttons into a segmented control, mirroring
// ``shadcn_qt.widgets.forms.ButtonGroup``. The wrapper owns the zero-margin
// layout and stamps each child with ``groupPosition`` so the stylesheet knows
// which corners to keep square.
class ShadcnButtonGroup : public QFrame {
    Q_OBJECT
public:
    explicit ShadcnButtonGroup(QWidget* parent = nullptr);

    void addButton(QWidget* button);
    QList<QWidget*> buttons() const;
    void clearButtons();

private:
    void syncPositions();

    QList<QWidget*> m_buttons;
    QHBoxLayout* m_layout;
};

} // namespace shadcn_qt
