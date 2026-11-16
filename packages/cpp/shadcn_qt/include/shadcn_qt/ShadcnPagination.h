#pragma once

#include <QFrame>

namespace shadcn_qt {

class ShadcnLabel;
class ShadcnPushButton;

// Previous/next pager with a "page / pages" counter, mirroring
// ``shadcn_qt.widgets.navigation.Pagination``. Values stay clamped to the page
// range, and ``pageChanged`` only fires when the visible page really moves.
class ShadcnPagination : public QFrame {
    Q_OBJECT
    Q_PROPERTY(int page READ page WRITE setPage)
    Q_PROPERTY(int pageCount READ pageCount WRITE setPageCount)
public:
    explicit ShadcnPagination(QWidget* parent = nullptr);

    int page() const;
    void setPage(int page);
    int pageCount() const;
    void setPageCount(int count);

    void next();
    void previous();

    ShadcnPushButton* previousButton() const;
    ShadcnPushButton* nextButton() const;
    ShadcnLabel* pageLabel() const;

signals:
    void pageChanged(int page);

private:
    void sync();

    int m_page;
    int m_requestedPage;
    int m_pageCount;
    ShadcnPushButton* m_previous;
    ShadcnPushButton* m_next;
    ShadcnLabel* m_label;
};

} // namespace shadcn_qt
