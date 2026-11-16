#include "shadcn_qt/ShadcnSheet.h"

#include "ComponentStyle_p.h"

#include <QtCore/QRect>
#include <QtGui/QShowEvent>
#include <QtWidgets/QWidget>
#include <algorithm>

namespace shadcn_qt {

namespace {

int clamp(int value, int low, int high)
{
    return std::max(low, std::min(high, value));
}

} // namespace

ShadcnSheet::ShadcnSheet(QWidget* parent, const QString& side, const QString& title, const QString& description)
    : ShadcnDialog(parent, title, description)
    , m_side(QStringLiteral("right"))
{
    setComponentId(QStringLiteral("sheet"));
    setModal(true);
    setSide(side);
}

QStringList ShadcnSheet::supportedSides()
{
    return {QStringLiteral("left"), QStringLiteral("right"), QStringLiteral("top"), QStringLiteral("bottom")};
}

QString ShadcnSheet::side() const
{
    return m_side;
}

void ShadcnSheet::setSide(const QString& side)
{
    if (!supportedSides().contains(side)) {
        qWarning("side must be one of left, right, top, bottom");
        return;
    }
    m_side = side;
    detail::refreshStyle(this);
}

QRect ShadcnSheet::geometryFor(QWidget* anchor) const
{
    if (anchor == nullptr) {
        return QRect(QPoint(0, 0), size());
    }

    const QRect area = anchor->rect();
    const QPoint origin = anchor->mapToGlobal(QPoint(0, 0));
    if (m_side == QLatin1String("left") || m_side == QLatin1String("right")) {
        const int width = clamp(qRound(area.width() * 0.38), 280, 420);
        const int x = m_side == QLatin1String("left") ? origin.x() : origin.x() + area.width() - width;
        return QRect(x, origin.y(), width, area.height());
    }

    const int height = clamp(qRound(area.height() * 0.4), 200, 360);
    const int y = m_side == QLatin1String("top") ? origin.y() : origin.y() + area.height() - height;
    return QRect(origin.x(), y, area.width(), height);
}

void ShadcnSheet::showEvent(QShowEvent* event)
{
    const QRect target = geometryFor(parentWidget());
    setGeometry(target);
    ShadcnDialog::showEvent(event);
}

} // namespace shadcn_qt
