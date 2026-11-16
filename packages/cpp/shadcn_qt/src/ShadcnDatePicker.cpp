#include "shadcn_qt/ShadcnDatePicker.h"

#include <QDate>

using namespace shadcn_qt;

ShadcnDatePicker::ShadcnDatePicker(QWidget* parent)
    : QDateEdit(parent)
{
    setObjectName(QStringLiteral("shadcn-qt-date-picker"));
    setProperty("shadcn_qt_component", QStringLiteral("date-picker"));
    setCalendarPopup(true);
    setDate(QDate::currentDate());
    setFixedHeight(36);
}
