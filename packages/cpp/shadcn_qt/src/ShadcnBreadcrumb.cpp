#include "shadcn_qt/ShadcnBreadcrumb.h"

#include <QBoxLayout>
#include <QWidget>

#include "shadcn_qt/ShadcnLabel.h"
#include "shadcn_qt/ShadcnPushButton.h"

using namespace shadcn_qt;

ShadcnBreadcrumb::ShadcnBreadcrumb(QWidget* parent)
    : QFrame(parent)
    , m_separator(QStringLiteral("/"))
    , m_layout(new QHBoxLayout(this))
{
    setObjectName(QStringLiteral("shadcn-qt-breadcrumb"));
    setProperty("shadcn_qt_component", QStringLiteral("breadcrumb"));
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(6);
    m_layout->addStretch(1);
}

void ShadcnBreadcrumb::setTexts(const QStringList& labels)
{
    QList<QPair<QString, QString>> items;
    items.reserve(labels.size());
    for (const QString& label : labels) {
        items.append({label, label});
    }
    setItems(items);
}

void ShadcnBreadcrumb::setItems(const QList<QPair<QString, QString>>& items)
{
    m_items = items;
    rebuild();
}

void ShadcnBreadcrumb::addItem(const QString& label, const QString& value)
{
    m_items.append({label, value.isEmpty() ? label : value});
    rebuild();
}

int ShadcnBreadcrumb::count() const
{
    return m_items.size();
}

QString ShadcnBreadcrumb::separator() const
{
    return m_separator;
}

void ShadcnBreadcrumb::setSeparator(const QString& separator)
{
    m_separator = separator;
    rebuild();
}

void ShadcnBreadcrumb::rebuild()
{
    while (m_layout->count() > 1) {
        QLayoutItem* item = m_layout->takeAt(0);
        if (QWidget* widget = item->widget()) {
            widget->deleteLater();
        }
        delete item;
    }

    for (int index = 0; index < m_items.size(); ++index) {
        const QString label = m_items.at(index).first;
        const QString value = m_items.at(index).second;

        auto* crumb = new ShadcnPushButton(label, this);
        crumb->setVariant(QStringLiteral("link"));
        crumb->setShadcnSize(QStringLiteral("sm"));
        connect(crumb, &QPushButton::clicked, this,
                [this, value]() { emit activated(value); });
        m_layout->insertWidget(m_layout->count() - 1, crumb);

        if (index + 1 < m_items.size()) {
            auto* glyph = new ShadcnLabel(m_separator, this);
            glyph->setVariant(QStringLiteral("muted"));
            m_layout->insertWidget(m_layout->count() - 1, glyph);
        }
    }
}
