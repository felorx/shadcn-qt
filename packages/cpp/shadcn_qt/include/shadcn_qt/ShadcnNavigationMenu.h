#pragma once

#include <QFrame>
#include <QList>

class QHBoxLayout;

namespace shadcn_qt {

class ShadcnPushButton;

// Row of ghost links that report the chosen entry, mirroring
// ``shadcn_qt.widgets.navigation.NavigationMenu``.
class ShadcnNavigationMenu : public QFrame {
    Q_OBJECT
public:
    explicit ShadcnNavigationMenu(QWidget* parent = nullptr);

    // Appends a ghost link. When ``value`` is empty the label doubles as the
    // reported value, exactly like the Python build.
    ShadcnPushButton* addItem(const QString& text, const QString& value = QString());

    QList<ShadcnPushButton*> items() const;
    QHBoxLayout* contentLayout() const;

signals:
    void activated(const QString& value);

private:
    QHBoxLayout* m_layout;
};

} // namespace shadcn_qt
