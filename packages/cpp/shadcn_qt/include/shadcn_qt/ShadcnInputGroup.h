#pragma once

#include <QFrame>

class QHBoxLayout;

namespace shadcn_qt {

class ShadcnInput;
class ShadcnLabel;

// Input flanked by muted prefix and suffix labels, mirroring
// ``shadcn_qt.widgets.forms.InputGroup``. While the embedded line edit holds
// focus the frame carries ``focused`` so the stylesheet can draw the ring on the
// whole row instead of on the edit alone.
class ShadcnInputGroup : public QFrame {
    Q_OBJECT
public:
    explicit ShadcnInputGroup(QWidget* parent = nullptr);

    ShadcnInput* input() const;
    ShadcnLabel* prefixLabel() const;
    ShadcnLabel* suffixLabel() const;

    QString prefix() const;
    void setPrefix(const QString& prefix);
    QString suffix() const;
    void setSuffix(const QString& suffix);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    QHBoxLayout* m_layout;
    ShadcnLabel* m_prefix;
    ShadcnInput* m_input;
    ShadcnLabel* m_suffix;
};

} // namespace shadcn_qt
