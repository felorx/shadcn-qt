#include "shadcn_qt/ShadcnSeparator.h"

#include "ComponentStyle_p.h"

#include <QWidget>

using namespace shadcn_qt;

namespace {

QFrame::Shape lineShape(bool horizontal)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return horizontal ? QFrame::Shape::HLine : QFrame::Shape::VLine;
#else
    return horizontal ? QFrame::HLine : QFrame::VLine;
#endif
}

} // namespace

ShadcnSeparator::ShadcnSeparator(QWidget* parent)
    : QFrame(parent)
{
    setObjectName(QStringLiteral("shadcn-qt-separator"));
    setProperty("shadcn_qt_component", QStringLiteral("separator"));
    setOrientation(QStringLiteral("horizontal"));
}

QStringList ShadcnSeparator::supportedOrientations()
{
    return {QStringLiteral("horizontal"), QStringLiteral("vertical")};
}

void ShadcnSeparator::setOrientation(const QString& orientation)
{
    const bool horizontal = orientation == QLatin1String("horizontal");
    if (!horizontal && orientation != QLatin1String("vertical")) {
        qWarning().noquote() << QStringLiteral("shadcn-qt: unsupported orientation value %1")
                                    .arg(orientation);
        return;
    }
    m_orientation = orientation;
    setFrameShape(lineShape(horizontal));
    // The rule is a one-pixel line, so the transparent axis stays unconstrained
    // while the visible axis is pinned.
    if (horizontal) {
        setFixedHeight(1);
        setMinimumWidth(0);
        setMaximumWidth(QWIDGETSIZE_MAX);
    } else {
        setFixedWidth(1);
        setMinimumHeight(0);
        setMaximumHeight(QWIDGETSIZE_MAX);
    }
    detail::refreshStyle(this);
}

QString ShadcnSeparator::orientation() const
{
    return m_orientation;
}
