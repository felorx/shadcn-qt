#pragma once

#include <QtWidgets/QCalendarWidget>

namespace shadcn_qt {

class ShadcnCalendar : public QCalendarWidget {
    Q_OBJECT

public:
    explicit ShadcnCalendar(QWidget* parent = nullptr);
};

}  // namespace shadcn_qt
