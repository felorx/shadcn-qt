#pragma once

#include <QtWidgets/QFrame>

class QVBoxLayout;
class QWidget;

namespace shadcn_qt {

class ShadcnLabel;

class ShadcnField : public QFrame {
    Q_OBJECT
    Q_PROPERTY(QString label READ label WRITE setLabel)
    Q_PROPERTY(QString description READ description WRITE setDescription)
    Q_PROPERTY(bool required READ isRequired WRITE setRequired)
    Q_PROPERTY(QString error READ error WRITE setError)

public:
    explicit ShadcnField(QWidget* parent = nullptr,
                         const QString& label = QStringLiteral("Field"),
                         const QString& description = QString());

    void setControl(QWidget* control);

    QString label() const;
    void setLabel(const QString& text);
    QString description() const;
    void setDescription(const QString& text);
    bool isRequired() const;
    void setRequired(bool required);
    QString error() const;
    void setError(const QString& text);

    ShadcnLabel* labelWidget() const;

private:
    QVBoxLayout* m_layout;
    ShadcnLabel* m_label;
    QWidget* m_controlContainer;
    QVBoxLayout* m_controlLayout;
    ShadcnLabel* m_description;
    ShadcnLabel* m_error;
    bool m_required;
    QString m_labelText;
};

}  // namespace shadcn_qt
