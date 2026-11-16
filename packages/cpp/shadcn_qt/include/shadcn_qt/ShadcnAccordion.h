#pragma once

#include <QtCore/QVector>
#include <QtWidgets/QFrame>

class QVBoxLayout;

namespace shadcn_qt {

class ShadcnCollapsible;

class ShadcnAccordion : public QFrame {
    Q_OBJECT
    Q_PROPERTY(bool exclusive READ isExclusive WRITE setExclusive)

public:
    explicit ShadcnAccordion(QWidget* parent = nullptr, bool exclusive = true);

    ShadcnCollapsible* addItem(QWidget* content, const QString& title);
    QVector<ShadcnCollapsible*> items() const;
    int count() const;
    int currentIndex() const;
    void setCurrentIndex(int index);

    bool isExclusive() const;
    void setExclusive(bool exclusive);

signals:
    void currentChanged(int index);

protected:
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    void focusTrigger(int index);

    QVBoxLayout* m_layout;
    QVector<ShadcnCollapsible*> m_items;
    bool m_exclusive;
};

}  // namespace shadcn_qt
