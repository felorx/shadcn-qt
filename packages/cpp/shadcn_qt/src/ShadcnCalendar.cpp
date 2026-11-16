#include "shadcn_qt/ShadcnCalendar.h"

#include <QtWidgets/QToolButton>

#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnCalendar::ShadcnCalendar(QWidget* parent)
    : QCalendarWidget(parent)
{
    detail::tagComponent(this, QStringLiteral("calendar"), QStringLiteral("shadcn-qt-calendar"));
    setGridVisible(false);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
#else
    setVerticalHeaderFormat(QCalendarWidget::NoVerticalHeader);
#endif
    const struct {
        const char* objectName;
        const char* accessibleName;
    } navigation[] = {
        {"qt_calendar_prevmonth", "Previous month"},
        {"qt_calendar_nextmonth", "Next month"},
    };
    for (const auto& entry : navigation) {
        auto* button = findChild<QToolButton*>(QString::fromLatin1(entry.objectName));
        if (button != nullptr) {
            button->setAccessibleName(QString::fromLatin1(entry.accessibleName));
        }
    }
}

}  // namespace shadcn_qt
