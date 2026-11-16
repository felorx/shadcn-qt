#pragma once

#include <QLabel>
#include <QString>

namespace shadcn_qt {

// Round avatar that shows initials until an image is set, mirroring
// ``shadcn_qt.widgets.display.Avatar``. Painting happens in the widget because
// only a painter can clip a square image to the circle.
class ShadcnAvatar : public QLabel {
    Q_OBJECT
    Q_PROPERTY(QString fallback READ fallback WRITE setFallback)
    Q_PROPERTY(int avatarSize READ avatarSize WRITE setAvatarSize)
public:
    explicit ShadcnAvatar(const QString& fallback = QStringLiteral("?"),
                          QWidget* parent = nullptr);

    QString fallback() const;
    void setFallback(const QString& fallback);
    int avatarSize() const;
    void setAvatarSize(int size);

    // Returns false when the file cannot be decoded, in which case the initials
    // stay visible.
    bool setImage(const QString& source);
    bool setImage(const QPixmap& pixmap);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QString m_fallback;
    int m_avatarSize;
    QPixmap m_pixmap;
};

} // namespace shadcn_qt
