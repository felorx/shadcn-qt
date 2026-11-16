#include "shadcn_qt/ShadcnSpinner.h"

#include <QPainter>
#include <QPen>
#include <QTimer>

using namespace shadcn_qt;

ShadcnSpinner::ShadcnSpinner(QWidget* parent)
    : QProgressBar(parent)
    , m_angle(0)
{
    setObjectName(QStringLiteral("shadcn-qt-spinner"));
    setProperty("shadcn_qt_component", QStringLiteral("spinner"));
    setRange(0, 0);
    setTextVisible(false);
    setFixedSize(16, 16);

    auto* timer = new QTimer(this);
    timer->setInterval(40);
    connect(timer, &QTimer::timeout, this, [this]() {
        m_angle = (m_angle - 18 + 360) % 360;
        update();
    });
    timer->start();
}

void ShadcnSpinner::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const QRectF bounds = QRectF(rect()).adjusted(2, 2, -2, -2);

    QColor track = palette().color(QPalette::Highlight);
    track.setAlpha(56);
    painter.setPen(QPen(track, 2));
    painter.drawEllipse(bounds);

    QPen pen(palette().color(QPalette::Highlight), 2);
    pen.setCapStyle(Qt::RoundCap);
    painter.setPen(pen);
    painter.drawArc(bounds, m_angle * 16, 100 * 16);
}
