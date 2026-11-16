#include "shadcn_qt/ShadcnField.h"

#include <QtWidgets/QVBoxLayout>

#include "shadcn_qt/ShadcnLabel.h"
#include "ComponentStyle_p.h"

namespace shadcn_qt {

ShadcnField::ShadcnField(QWidget* parent, const QString& label, const QString& description)
    : QFrame(parent), m_required(false), m_labelText(label)
{
    detail::tagComponent(this, QStringLiteral("field"), QStringLiteral("shadcn-qt-field"));
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(6);

    m_label = new ShadcnLabel(label, this);
    m_label->setVariant(QStringLiteral("small"));

    m_controlContainer = new QWidget(this);
    m_controlLayout = new QVBoxLayout(m_controlContainer);
    m_controlLayout->setContentsMargins(0, 0, 0, 0);

    m_description = new ShadcnLabel(description, this);
    m_description->setVariant(QStringLiteral("muted"));

    m_error = new ShadcnLabel(QString(), this);
    m_error->setVariant(QStringLiteral("destructive"));
    m_error->hide();

    m_layout->addWidget(m_label);
    m_layout->addWidget(m_controlContainer);
    m_layout->addWidget(m_description);
    m_layout->addWidget(m_error);
}

void ShadcnField::setControl(QWidget* control)
{
    while (m_controlLayout->count() > 0) {
        QLayoutItem* item = m_controlLayout->takeAt(0);
        if (item->widget() != nullptr) {
            item->widget()->setParent(nullptr);
        }
        delete item;
    }
    if (control != nullptr) {
        m_controlLayout->addWidget(control);
    }
}

QString ShadcnField::label() const
{
    return m_required ? m_labelText + QStringLiteral(" *") : m_labelText;
}

void ShadcnField::setLabel(const QString& text)
{
    m_labelText = text;
    m_label->setText(label());
}

QString ShadcnField::description() const
{
    return m_description->text();
}

void ShadcnField::setDescription(const QString& text)
{
    m_description->setText(text);
}

bool ShadcnField::isRequired() const
{
    return m_required;
}

void ShadcnField::setRequired(bool required)
{
    m_required = required;
    m_label->setText(label());
}

QString ShadcnField::error() const
{
    return m_error->text();
}

void ShadcnField::setError(const QString& text)
{
    m_error->setText(text);
    m_error->setVisible(!text.isEmpty());
}

ShadcnLabel* ShadcnField::labelWidget() const
{
    return m_label;
}

}  // namespace shadcn_qt
