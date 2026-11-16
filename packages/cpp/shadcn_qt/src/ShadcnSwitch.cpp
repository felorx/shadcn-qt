#include "shadcn_qt/ShadcnSwitch.h"

#include <QEasingCurve>
#include <QFontMetrics>
#include <QPainter>
#include <QPainterPath>
#include <QVariantAnimation>

using namespace shadcn_qt;

namespace {

constexpr int kTrackWidth = 36;
constexpr int kTrackHeight = 20;
constexpr int kThumbSize = 16;
constexpr int kGap = 8;

} // namespace

ShadcnSwitch::ShadcnSwitch(const QString& text, QWidget* parent)
    : QCheckBox(text, parent)
    , m_thumbPosition(isChecked() ? 1.0 : 0.0)
    , m_animation(new QVariantAnimation(this))
{
    setObjectName(QStringLiteral("shadcn-qt-switch"));
    setProperty("shadcn_qt_component", QStringLiteral("switch"));
    setMouseTracking(true);

    m_animation->setDuration(150);
    m_animation->setEasingCurve(QEasingCurve::OutCubic);
    connect(m_animation, &QVariantAnimation::valueChanged, this, [this](const QVariant& value) {
        m_thumbPosition = value.toReal();
        update();
    });
    connect(this, &QCheckBox::toggled, this, &ShadcnSwitch::animateThumb);
}

QSize ShadcnSwitch::sizeHint() const
{
    QSize base = QCheckBox::sizeHint();
    base.setWidth(kTrackWidth + (text().isEmpty() ? 0 : kGap + fontMetrics().horizontalAdvance(text())));
    base.setHeight(qMax(kTrackHeight, base.height()));
    return base;
}

void ShadcnSwitch::animateThumb(bool checked)
{
    m_animation->stop();
    m_animation->setStartValue(m_thumbPosition);
    m_animation->setEndValue(checked ? 1.0 : 0.0);
    m_animation->start();
}

void ShadcnSwitch::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const QRectF track(0.0, (height() - kTrackHeight) / 2.0, kTrackWidth, kTrackHeight);

    if (hasFocus()) {
        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(palette().color(QPalette::Highlight), 2));
        painter.drawRoundedRect(track.adjusted(-1.5, -1.5, 1.5, 1.5), 12, 12);
    }

    QColor trackColor = isChecked() ? palette().color(QPalette::Highlight)
                                    : palette().color(QPalette::Mid);
    if (!isEnabled()) {
        trackColor.setAlpha(128);
    }
    painter.setPen(Qt::NoPen);
    painter.setBrush(trackColor);
    painter.drawRoundedRect(track, 10, 10);

    const qreal thumbX = track.left() + 2.0 + ((kTrackWidth - kThumbSize - 4.0) * m_thumbPosition);
    const QRectF thumb(thumbX, track.top() + 2.0, kThumbSize, kThumbSize);
    painter.setBrush(palette().color(QPalette::Window));
    painter.drawEllipse(thumb);

    if (!text().isEmpty()) {
        const QPalette::ColorGroup group = isEnabled() ? QPalette::Active : QPalette::Disabled;
        painter.setPen(palette().color(group, QPalette::WindowText));
        const QRectF textRect(track.right() + kGap, 0.0, width() - track.right() - kGap,
                              height());
        painter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter, text());
    }
}
