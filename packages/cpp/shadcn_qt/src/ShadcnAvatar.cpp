#include "shadcn_qt/ShadcnAvatar.h"

#include <QPainter>
#include <QPainterPath>
#include <QPixmap>

using namespace shadcn_qt;

ShadcnAvatar::ShadcnAvatar(const QString& fallback, QWidget* parent)
    : QLabel(fallback, parent)
    , m_fallback(fallback)
    , m_avatarSize(40)
{
    setObjectName(QStringLiteral("shadcn-qt-avatar"));
    setProperty("shadcn_qt_component", QStringLiteral("avatar"));
    setAlignment(Qt::AlignCenter);
    setScaledContents(false);
    setAvatarSize(40);
}

QString ShadcnAvatar::fallback() const
{
    return m_fallback;
}

void ShadcnAvatar::setFallback(const QString& fallback)
{
    m_fallback = fallback;
    if (m_pixmap.isNull()) {
        setText(fallback);
    }
}

int ShadcnAvatar::avatarSize() const
{
    return m_avatarSize;
}

void ShadcnAvatar::setAvatarSize(int size)
{
    m_avatarSize = qMax(16, size);
    setFixedSize(m_avatarSize, m_avatarSize);
    update();
}

bool ShadcnAvatar::setImage(const QString& source)
{
    return setImage(QPixmap(source));
}

bool ShadcnAvatar::setImage(const QPixmap& pixmap)
{
    if (pixmap.isNull()) {
        m_pixmap = QPixmap();
        setText(m_fallback);
        update();
        return false;
    }
    m_pixmap = pixmap;
    setText(QString());
    update();
    return true;
}

void ShadcnAvatar::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    const QRectF bounds = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    painter.setPen(QPen(palette().color(QPalette::Mid), 1));
    painter.setBrush(palette().color(QPalette::Button));
    painter.drawEllipse(bounds);

    if (!m_pixmap.isNull()) {
        QPainterPath clip;
        clip.addEllipse(bounds.adjusted(1, 1, -1, -1));
        painter.save();
        painter.setClipPath(clip);
        const QPixmap scaled = m_pixmap.scaled(size(), Qt::KeepAspectRatioByExpanding,
                                               Qt::SmoothTransformation);
        const int x = (width() - scaled.width()) / 2;
        const int y = (height() - scaled.height()) / 2;
        painter.drawPixmap(x, y, scaled);
        painter.restore();
        return;
    }

    painter.setPen(palette().color(QPalette::PlaceholderText));
    painter.drawText(rect(), Qt::AlignCenter, m_fallback);
}
