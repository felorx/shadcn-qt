#pragma once

#include <QFrame>

class QListWidget;
class QListWidgetItem;
class QVBoxLayout;

namespace shadcn_qt {

class ShadcnInput;

// Search box plus result list, mirroring ``shadcn_qt.widgets.navigation.Command``.
// Typing filters the list; the down and up arrows hand focus to the list and the
// return key activates the first visible entry.
class ShadcnCommand : public QFrame {
    Q_OBJECT
public:
    explicit ShadcnCommand(QWidget* parent = nullptr);

    ShadcnInput* searchInput() const { return m_search; }
    QListWidget* listWidget() const { return m_list; }

    void setItems(const QStringList& items);
    void addItem(const QString& label, const QString& value = QString());

    QListWidgetItem* firstVisibleItem() const;
    QListWidgetItem* lastVisibleItem() const;

    // Emits selected() for an item, using its stored value when it has one.
    void activate(QListWidgetItem* item);

signals:
    void selected(const QString& value);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void applyFilter(const QString& text);

    ShadcnInput* m_search;
    QListWidget* m_list;
    QVBoxLayout* m_layout;
};

} // namespace shadcn_qt
