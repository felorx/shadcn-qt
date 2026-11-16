#pragma once

#include <QtCore/QHash>
#include <QtWidgets/QGroupBox>

class QButtonGroup;
class QVBoxLayout;

namespace shadcn_qt {

class ShadcnRadioButton;

class ShadcnRadioGroup : public QGroupBox {
    Q_OBJECT
    Q_PROPERTY(QString selectedValue READ value WRITE setValue)

public:
    explicit ShadcnRadioGroup(QWidget* parent = nullptr);

    ShadcnRadioButton* addOption(const QString& value, const QString& label = QString());
    QString value() const;
    void setValue(const QString& value);
    int count() const;

signals:
    void valueChanged(const QString& value);

private:
    QButtonGroup* m_group;
    QVBoxLayout* m_layout;
    QHash<QString, ShadcnRadioButton*> m_buttons;
    QStringList m_order;
};

}  // namespace shadcn_qt
