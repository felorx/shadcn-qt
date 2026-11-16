#include "shadcn_qt/ShadcnTable.h"

#include <QHeaderView>

using namespace shadcn_qt;

ShadcnTable::ShadcnTable(QWidget* parent)
    : QTableWidget(parent)
{
    setObjectName(QStringLiteral("shadcn-qt-table"));
    setProperty("shadcn_qt_component", QStringLiteral("table"));
    setAlternatingRowColors(false);
    setShowGrid(false);
    verticalHeader()->setVisible(false);
    verticalHeader()->setDefaultSectionSize(40);
    horizontalHeader()->setFixedHeight(40);
}
