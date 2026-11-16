#include "shadcn_qt/ShadcnCarousel.h"

#include "ComponentStyle_p.h"
#include "shadcn_qt/ShadcnPushButton.h"

#include <QtGui/QKeyEvent>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QVBoxLayout>

namespace shadcn_qt {

ShadcnCarousel::ShadcnCarousel(QWidget* parent)
    : QFrame(parent)
    , m_stack(new QStackedWidget(this))
    , m_previous(new ShadcnPushButton(QStringLiteral("<"), this))
    , m_next(new ShadcnPushButton(QStringLiteral(">"), this))
{
    detail::tagComponent(this, QStringLiteral("carousel"), QStringLiteral("shadcn-qt-carousel"));
    setFocusPolicy(Qt::StrongFocus);
    setAccessibleName(QStringLiteral("Carousel"));

    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(8);
    outer->addWidget(m_stack, 1);

    auto* controls = new QHBoxLayout();
    controls->setContentsMargins(0, 0, 0, 0);
    controls->setSpacing(8);
    controls->addStretch(1);

    m_previous->setVariant(QStringLiteral("outline"));
    m_previous->setShadcnSize(QStringLiteral("icon"));
    m_previous->setAccessibleName(QStringLiteral("Previous slide"));
    m_next->setVariant(QStringLiteral("outline"));
    m_next->setShadcnSize(QStringLiteral("icon"));
    m_next->setAccessibleName(QStringLiteral("Next slide"));
    controls->addWidget(m_previous);
    controls->addWidget(m_next);
    outer->addLayout(controls);

    connect(m_previous, &QAbstractButton::clicked, this, &ShadcnCarousel::previous);
    connect(m_next, &QAbstractButton::clicked, this, &ShadcnCarousel::next);
    connect(m_stack, &QStackedWidget::currentChanged, this, [this](int) { sync(); });
    sync();
}

void ShadcnCarousel::addWidget(QWidget* widget)
{
    if (widget == nullptr) {
        return;
    }
    m_stack->addWidget(widget);
    sync();
}

int ShadcnCarousel::count() const
{
    return m_stack->count();
}

int ShadcnCarousel::currentIndex() const
{
    return m_stack->currentIndex();
}

void ShadcnCarousel::setCurrentIndex(int index)
{
    if (m_stack->count() == 0) {
        return;
    }
    m_stack->setCurrentIndex(qBound(0, index, m_stack->count() - 1));
    sync();
}

void ShadcnCarousel::next()
{
    setCurrentIndex(currentIndex() + 1);
}

void ShadcnCarousel::previous()
{
    setCurrentIndex(currentIndex() - 1);
}

QWidget* ShadcnCarousel::currentWidget() const
{
    return m_stack->currentWidget();
}

ShadcnPushButton* ShadcnCarousel::previousButton() const
{
    return m_previous;
}

ShadcnPushButton* ShadcnCarousel::nextButton() const
{
    return m_next;
}

void ShadcnCarousel::sync()
{
    const int total = m_stack->count();
    if (total == 0) {
        setAccessibleDescription(QStringLiteral("No slides"));
    } else {
        setAccessibleDescription(QStringLiteral("Slide %1 of %2").arg(currentIndex() + 1).arg(total));
    }
    m_previous->setEnabled(total > 1 && currentIndex() > 0);
    m_next->setEnabled(total > 1 && currentIndex() < total - 1);
}

void ShadcnCarousel::keyPressEvent(QKeyEvent* event)
{
    switch (event->key()) {
    case Qt::Key_Left:
        previous();
        return;
    case Qt::Key_Right:
        next();
        return;
    case Qt::Key_Home:
        setCurrentIndex(0);
        return;
    case Qt::Key_End:
        setCurrentIndex(count() - 1);
        return;
    default:
        break;
    }
    QFrame::keyPressEvent(event);
}

} // namespace shadcn_qt
