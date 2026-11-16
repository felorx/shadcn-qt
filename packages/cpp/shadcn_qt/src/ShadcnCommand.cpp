#include "shadcn_qt/ShadcnCommand.h"

#include <QKeyEvent>
#include <QListWidget>
#include <QVBoxLayout>

#include "ComponentStyle_p.h"
#include "shadcn_qt/ShadcnInput.h"

namespace shadcn_qt {

ShadcnCommand::ShadcnCommand(QWidget* parent)
    : QFrame(parent)
{
    detail::tagComponent(this, QStringLiteral("command"), QStringLiteral("shadcn-qt-command"));
    setAccessibleName(QStringLiteral("Command menu"));

    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(8, 8, 8, 8);
    m_layout->setSpacing(6);

    m_search = new ShadcnInput(this);
    m_search->setPlaceholderText(QStringLiteral("Type a command or search…"));
    m_search->setAccessibleName(QStringLiteral("Command search"));

    m_list = new QListWidget(this);
    m_list->setAccessibleName(QStringLiteral("Command results"));

    m_layout->addWidget(m_search);
    m_layout->addWidget(m_list, 1);

    m_search->installEventFilter(this);
    connect(m_search, &QLineEdit::textChanged, this, &ShadcnCommand::applyFilter);
    connect(m_list, &QListWidget::itemActivated, this, &ShadcnCommand::activate);
}

void ShadcnCommand::setItems(const QStringList& items)
{
    m_list->clear();
    for (const QString& item : items) {
        addItem(item);
    }
}

void ShadcnCommand::addItem(const QString& label, const QString& value)
{
    auto* item = new QListWidgetItem(label, m_list);
    item->setData(Qt::UserRole, value.isEmpty() ? label : value);
}

QListWidgetItem* ShadcnCommand::firstVisibleItem() const
{
    for (int index = 0; index < m_list->count(); ++index) {
        QListWidgetItem* item = m_list->item(index);
        if (!item->isHidden()) {
            return item;
        }
    }
    return nullptr;
}

QListWidgetItem* ShadcnCommand::lastVisibleItem() const
{
    for (int index = m_list->count() - 1; index >= 0; --index) {
        QListWidgetItem* item = m_list->item(index);
        if (!item->isHidden()) {
            return item;
        }
    }
    return nullptr;
}

void ShadcnCommand::activate(QListWidgetItem* item)
{
    if (item == nullptr) {
        return;
    }
    const QString value = item->data(Qt::UserRole).toString();
    emit selected(value.isEmpty() ? item->text() : value);
}

void ShadcnCommand::applyFilter(const QString& text)
{
    const QString query = text.toCaseFolded();
    for (int index = 0; index < m_list->count(); ++index) {
        QListWidgetItem* item = m_list->item(index);
        item->setHidden(!item->text().toCaseFolded().contains(query));
    }
}

bool ShadcnCommand::eventFilter(QObject* watched, QEvent* event)
{
    if (watched == m_search && event->type() == QEvent::KeyPress) {
        auto* key = static_cast<QKeyEvent*>(event);
        if (key->key() == Qt::Key_Down || key->key() == Qt::Key_Up) {
            QListWidgetItem* item =
                key->key() == Qt::Key_Down ? firstVisibleItem() : lastVisibleItem();
            if (item != nullptr) {
                m_list->setCurrentItem(item);
                m_list->setFocus();
                return true;
            }
        } else if (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter) {
            QListWidgetItem* item = firstVisibleItem();
            if (item != nullptr) {
                activate(item);
                return true;
            }
        }
    }
    return QFrame::eventFilter(watched, event);
}

} // namespace shadcn_qt
