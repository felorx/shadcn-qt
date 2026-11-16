#include "shadcn_qt/ShadcnInputOTP.h"

#include "ComponentStyle_p.h"
#include "shadcn_qt/ShadcnInput.h"

#include <QtCore/QEvent>
#include <QtGui/QKeyEvent>
#include <QtWidgets/QApplication>
#include <QtGui/QClipboard>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLineEdit>

namespace shadcn_qt {

ShadcnInputOTP::ShadcnInputOTP(QWidget* parent, int length)
    : QFrame(parent)
    , m_layout(new QHBoxLayout(this))
    , m_length(0)
    , m_syncing(false)
{
    detail::tagComponent(this, QStringLiteral("input-otp"), QStringLiteral("shadcn-qt-input-otp"));
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(6);
    setLength(length);
}

int ShadcnInputOTP::length() const
{
    return m_length;
}

void ShadcnInputOTP::setLength(int length)
{
    if (length < 1) {
        qWarning("length must be positive");
        return;
    }
    m_length = length;
    rebuild();
}

void ShadcnInputOTP::rebuild()
{
    for (QLineEdit* slot : m_slots) {
        m_layout->removeWidget(slot);
        slot->deleteLater();
    }
    m_slots.clear();

    for (int index = 0; index < m_length; ++index) {
        auto* slot = new ShadcnInput(this);
        slot->setMaxLength(1);
        slot->setAlignment(Qt::AlignCenter);
        slot->setFixedSize(36, 36);
        slot->installEventFilter(this);
        connect(slot, &QLineEdit::textChanged, this, [this, index](const QString& character) {
            if (m_syncing) {
                return;
            }
            if (!character.isEmpty() && index + 1 < m_slots.size()) {
                focusSlot(index + 1);
            }
            const QString value = text();
            emit textChanged(value);
            if (!value.contains(QLatin1Char(' '))) {
                emit complete(value);
            }
        });
        m_slots.append(slot);
        m_layout->addWidget(slot);
    }
    syncAccessibleName();
}

QString ShadcnInputOTP::text() const
{
    QString value;
    for (QLineEdit* slot : m_slots) {
        const QString character = slot->text();
        value += character.isEmpty() ? QStringLiteral(" ") : character;
    }
    return value;
}

void ShadcnInputOTP::setText(const QString& text)
{
    m_syncing = true;
    for (int index = 0; index < m_slots.size(); ++index) {
        m_slots.at(index)->setText(index < text.size() ? text.mid(index, 1) : QString());
    }
    m_syncing = false;
}

void ShadcnInputOTP::clear()
{
    m_syncing = true;
    for (QLineEdit* slot : m_slots) {
        slot->clear();
    }
    m_syncing = false;
}

QLineEdit* ShadcnInputOTP::slot(int index) const
{
    if (index < 0 || index >= m_slots.size()) {
        return nullptr;
    }
    return m_slots.at(index);
}

void ShadcnInputOTP::focusSlot(int index)
{
    if (QLineEdit* target = slot(index)) {
        target->setFocus(Qt::OtherFocusReason);
        target->selectAll();
    }
}

void ShadcnInputOTP::focusPreviousSlot(int index)
{
    if (QLineEdit* target = slot(index - 1)) {
        target->clear();
        target->setFocus(Qt::OtherFocusReason);
    }
}

void ShadcnInputOTP::insertText(int index, const QString& text)
{
    const QString digits = text.trimmed();
    if (digits.isEmpty()) {
        return;
    }

    m_syncing = true;
    int position = index;
    for (const QChar character : digits) {
        if (position >= m_slots.size()) {
            break;
        }
        m_slots.at(position)->setText(QString(character));
        ++position;
    }
    m_syncing = false;
    focusSlot(position < m_slots.size() ? position : m_slots.size() - 1);

    const QString value = ShadcnInputOTP::text();
    emit textChanged(value);
    if (!value.contains(QLatin1Char(' '))) {
        emit complete(value);
    }
}

int ShadcnInputOTP::indexOf(QObject* watched) const
{
    for (int index = 0; index < m_slots.size(); ++index) {
        if (static_cast<QObject*>(m_slots.at(index)) == watched) {
            return index;
        }
    }
    return -1;
}

void ShadcnInputOTP::syncAccessibleName()
{
    setAccessibleName(QStringLiteral("One-time code"));
    for (int index = 0; index < m_slots.size(); ++index) {
        m_slots.at(index)->setAccessibleName(
            QStringLiteral("Digit %1 of %2").arg(index + 1).arg(m_slots.size()));
    }
}

bool ShadcnInputOTP::eventFilter(QObject* watched, QEvent* event)
{
    const int index = indexOf(watched);
    auto* slotEdit = qobject_cast<QLineEdit*>(watched);
    if (index < 0 || slotEdit == nullptr) {
        return QFrame::eventFilter(watched, event);
    }

    const QEvent::Type type = event->type();
    if (type == QEvent::KeyPress) {
        auto* keyEvent = static_cast<QKeyEvent*>(event);
        const int key = keyEvent->key();
        if (key == Qt::Key_Backspace && slotEdit->text().isEmpty() && index > 0) {
            focusPreviousSlot(index);
            return true;
        }
        if (key == Qt::Key_V && keyEvent->matches(QKeySequence::Paste)) {
            insertText(index, QApplication::clipboard()->text());
            return true;
        }
    } else if (type == QEvent::FocusIn) {
        slotEdit->selectAll();
    }

    return QFrame::eventFilter(watched, event);
}

} // namespace shadcn_qt
