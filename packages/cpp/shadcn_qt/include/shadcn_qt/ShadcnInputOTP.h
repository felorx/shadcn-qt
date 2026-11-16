#pragma once

#include <QFrame>
#include <QString>

class QLineEdit;
class QHBoxLayout;

namespace shadcn_qt {

// One box per digit, mirroring ``shadcn_qt.widgets.forms.InputOTP``. Typing
// advances to the next slot, backspace on an empty slot steps back, and
// pasting spreads the clipboard across the remaining slots.
class ShadcnInputOTP : public QFrame {
    Q_OBJECT
    Q_PROPERTY(int length READ length WRITE setLength)
public:
    explicit ShadcnInputOTP(QWidget* parent = nullptr, int length = 6);

    int length() const;
    void setLength(int length);

    QString text() const;
    void setText(const QString& text);
    void clear();

    QLineEdit* slot(int index) const;
    void focusSlot(int index);
    void focusPreviousSlot(int index);
    void insertText(int index, const QString& text);

signals:
    void textChanged(const QString& text);
    void complete(const QString& text);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void rebuild();
    void syncAccessibleName();
    int indexOf(QObject* watched) const;

    QHBoxLayout* m_layout;
    QList<QLineEdit*> m_slots;
    int m_length;
    bool m_syncing;
};

} // namespace shadcn_qt
