#include "shadcn_qt/ShadcnCollapsible.h"

#include <QAbstractButton>
#include <QPainter>
#include <QPainterPath>
#include <QVBoxLayout>

#include "shadcn_qt/ShadcnPushButton.h"

#include "ComponentStyle_p.h"

using namespace shadcn_qt;

namespace {

// Ghost trigger with a chevron, matching the Python ``_CollapsibleTrigger``. It
// adds no signals, so it needs no Q_OBJECT and stays in this translation unit.
class CollapsibleTrigger : public ShadcnPushButton {
public:
    explicit CollapsibleTrigger(QWidget* parent)
        : ShadcnPushButton(QString(), parent)
        , m_expanded(true)
    {
        setVariant(QStringLiteral("ghost"));
        setShadcnSize(QStringLiteral("sm"));
        setCheckable(true);
    }

    void sync(const QString& title, bool expanded)
    {
        m_expanded = expanded;
        setText(title);
        setAccessibleName(QStringLiteral("%1: %2").arg(title,
            expanded ? QStringLiteral("expanded") : QStringLiteral("collapsed")));
        update();
    }

protected:
    void paintEvent(QPaintEvent* event) override
    {
        ShadcnPushButton::paintEvent(event);

        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);
        painter.setPen(QPen(palette().color(QPalette::ButtonText), 1.5));

        const qreal centerX = width() - 18.0;
        const qreal centerY = height() / 2.0;
        const qreal half = 4.0;
        QPainterPath chevron;
        if (m_expanded) {
            chevron.moveTo(centerX - half, centerY + half / 2.0);
            chevron.lineTo(centerX, centerY - half / 2.0);
            chevron.lineTo(centerX + half, centerY + half / 2.0);
        } else {
            chevron.moveTo(centerX - half, centerY - half / 2.0);
            chevron.lineTo(centerX, centerY + half / 2.0);
            chevron.lineTo(centerX + half, centerY - half / 2.0);
        }
        painter.drawPath(chevron);
    }

private:
    bool m_expanded;
};

} // namespace

ShadcnCollapsible::ShadcnCollapsible(const QString& title, QWidget* parent)
    : QFrame(parent)
    , m_title(title)
    , m_expanded(true)
    , m_trigger(new CollapsibleTrigger(this))
    , m_content(new QWidget(this))
    , m_layout(new QVBoxLayout(this))
    , m_contentLayout(new QVBoxLayout(m_content))
{
    setObjectName(QStringLiteral("shadcn-qt-collapsible"));
    setProperty("shadcn_qt_component", QStringLiteral("collapsible"));

    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
    m_contentLayout->setContentsMargins(8, 8, 8, 8);
    m_contentLayout->setSpacing(4);

    QSizePolicy policy = m_trigger->sizePolicy();
    policy.setHorizontalPolicy(QSizePolicy::Expanding);
    m_trigger->setSizePolicy(policy);

    m_layout->addWidget(m_trigger);
    m_layout->addWidget(m_content);

    connect(m_trigger, &QAbstractButton::clicked, this, [this]() {
        setExpanded(!m_expanded);
    });
    syncTrigger();
}

QString ShadcnCollapsible::title() const
{
    return m_title;
}

void ShadcnCollapsible::setTitle(const QString& title)
{
    m_title = title;
    syncTrigger();
}

bool ShadcnCollapsible::isExpanded() const
{
    return m_expanded;
}

void ShadcnCollapsible::setExpanded(bool expanded)
{
    if (m_expanded == expanded) {
        syncTrigger();
        return;
    }
    m_expanded = expanded;
    m_content->setVisible(expanded);
    syncTrigger();
    detail::refreshStyle(this);
    emit expandedChanged(expanded);
}

QAbstractButton* ShadcnCollapsible::trigger() const
{
    return m_trigger;
}

QWidget* ShadcnCollapsible::content() const
{
    return m_content;
}

QVBoxLayout* ShadcnCollapsible::contentLayout() const
{
    return m_contentLayout;
}

void ShadcnCollapsible::syncTrigger()
{
    m_trigger->setChecked(m_expanded);
    static_cast<CollapsibleTrigger*>(m_trigger)->sync(m_title, m_expanded);
    m_content->setVisible(m_expanded);
}
