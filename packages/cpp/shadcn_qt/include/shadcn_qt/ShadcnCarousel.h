#pragma once

#include <QFrame>
#include <QStringList>

class QStackedWidget;
class QHBoxLayout;

namespace shadcn_qt {

class ShadcnPushButton;

// Slide deck of widgets with previous/next buttons, mirroring
// ``shadcn_qt.widgets.composites.Carousel``. Left/right/Home/End move the deck
// when it holds focus, and the accessible description tracks the position.
class ShadcnCarousel : public QFrame {
    Q_OBJECT
public:
    explicit ShadcnCarousel(QWidget* parent = nullptr);

    void addWidget(QWidget* widget);
    int count() const;
    int currentIndex() const;
    void setCurrentIndex(int index);
    void next();
    void previous();

    QWidget* currentWidget() const;
    ShadcnPushButton* previousButton() const;
    ShadcnPushButton* nextButton() const;

signals:
    void currentChanged(int index);

protected:
    void keyPressEvent(QKeyEvent* event) override;

private:
    void sync();

    QStackedWidget* m_stack;
    ShadcnPushButton* m_previous;
    ShadcnPushButton* m_next;
};

} // namespace shadcn_qt
