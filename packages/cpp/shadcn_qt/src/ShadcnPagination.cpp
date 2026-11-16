#include "shadcn_qt/ShadcnPagination.h"

#include <QBoxLayout>
#include <algorithm>

#include "shadcn_qt/ShadcnLabel.h"
#include "shadcn_qt/ShadcnPushButton.h"

using namespace shadcn_qt;

ShadcnPagination::ShadcnPagination(QWidget* parent)
    : QFrame(parent)
    , m_page(1)
    , m_requestedPage(1)
    , m_pageCount(1)
    , m_previous(new ShadcnPushButton(QStringLiteral("Previous"), this))
    , m_next(new ShadcnPushButton(QStringLiteral("Next"), this))
    , m_label(new ShadcnLabel(QStringLiteral("1 / 1"), this))
{
    setObjectName(QStringLiteral("shadcn-qt-pagination"));
    setProperty("shadcn_qt_component", QStringLiteral("pagination"));

    m_previous->setVariant(QStringLiteral("outline"));
    m_previous->setShadcnSize(QStringLiteral("sm"));
    m_next->setVariant(QStringLiteral("outline"));
    m_next->setShadcnSize(QStringLiteral("sm"));
    m_label->setVariant(QStringLiteral("small"));

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);
    layout->addStretch(1);
    layout->addWidget(m_previous);
    layout->addWidget(m_label);
    layout->addWidget(m_next);
    layout->addStretch(1);

    connect(m_previous, &QPushButton::clicked, this, &ShadcnPagination::previous);
    connect(m_next, &QPushButton::clicked, this, &ShadcnPagination::next);

    sync();
}

int ShadcnPagination::page() const
{
    return m_page;
}

void ShadcnPagination::setPage(int page)
{
    m_requestedPage = std::max(1, page);
    const int clamped = std::min(m_requestedPage, m_pageCount);
    const bool changed = clamped != m_page;
    m_page = clamped;
    sync();
    if (changed) {
        emit pageChanged(m_page);
    }
}

int ShadcnPagination::pageCount() const
{
    return m_pageCount;
}

void ShadcnPagination::setPageCount(int count)
{
    const int previousPage = m_page;
    m_pageCount = std::max(1, count);
    m_page = std::min(m_requestedPage, m_pageCount);
    sync();
    if (m_page != previousPage) {
        emit pageChanged(m_page);
    }
}

void ShadcnPagination::next()
{
    setPage(m_page + 1);
}

void ShadcnPagination::previous()
{
    setPage(m_page - 1);
}

ShadcnPushButton* ShadcnPagination::previousButton() const
{
    return m_previous;
}

ShadcnPushButton* ShadcnPagination::nextButton() const
{
    return m_next;
}

ShadcnLabel* ShadcnPagination::pageLabel() const
{
    return m_label;
}

void ShadcnPagination::sync()
{
    m_label->setText(QStringLiteral("%1 / %2").arg(m_page).arg(m_pageCount));
    m_previous->setEnabled(m_page > 1);
    m_next->setEnabled(m_page < m_pageCount);
}
