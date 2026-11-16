#pragma once

#include <QPlainTextEdit>

namespace shadcn_qt {

// Multi-line text entry that mirrors ``shadcn_qt.widgets.controls.TextArea``.
// The ``invalid`` property is a declared meta-property so the style sheet can
// match ``[invalid="true"]`` without an extra dynamic property.
class ShadcnTextArea : public QPlainTextEdit {
    Q_OBJECT
    Q_PROPERTY(bool invalid READ isInvalid WRITE setInvalid)
public:
    explicit ShadcnTextArea(QWidget* parent = nullptr);

    bool isInvalid() const;
    void setInvalid(bool invalid);

private:
    bool m_invalid = false;
};

} // namespace shadcn_qt
