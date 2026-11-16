#pragma once

#include <QColor>
#include <QDebug>
#include <QStyle>
#include <QString>
#include <QVariant>
#include <QWidget>
#include <QtGlobal>

#include <initializer_list>

namespace shadcn_qt {
namespace detail {

// Mirrors ``initialize_component`` from the Python layer: the QSS rules match on
// the component id, and the object name is what a Designer form (or a test)
// looks the widget up by.
inline void tagComponent(QWidget* widget, const QString& component, const QString& objectName)
{
    widget->setObjectName(objectName);
    widget->setProperty("shadcn_qt_component", component);
}

// Qt reads a widget's dynamic properties when its style is polished, so every
// setter in this directory funnels through the same repolish helper.
inline void refreshStyle(QWidget* widget)
{
    if (!widget) {
        return;
    }
    if (QStyle* widgetStyle = widget->style()) {
        widgetStyle->unpolish(widget);
        widgetStyle->polish(widget);
    }
    widget->update();
}

// Widgets that paint themselves ask the palette for the two colours the Python
// layer resolves through ``semantic_color``. Both bindings expose the same
// palette roles, so the mapping stays inside this helper.
inline QColor semanticColor(const QWidget* widget, const QString& token)
{
    if (token == QLatin1String("primary")) {
        return widget->palette().color(QPalette::Highlight);
    }
    if (token == QLatin1String("primaryForeground")) {
        return widget->palette().color(QPalette::HighlightedText);
    }
    if (token == QLatin1String("mutedForeground")) {
        return widget->palette().color(QPalette::PlaceholderText);
    }
    if (token == QLatin1String("border")) {
        return widget->palette().color(QPalette::Mid);
    }
    return widget->palette().color(QPalette::Text);
}

// The Python layer raises ValueError for an unknown choice. A C++ setter keeps
// the previous value and warns instead: a Designer property edit must never
// leave a widget pointing at a style rule that does not exist.
inline bool setChoiceProperty(QWidget* widget, const char* property, QString& slot,
                              const QString& value,
                              std::initializer_list<const char*> allowed)
{
    for (const char* candidate : allowed) {
        if (value == QLatin1String(candidate)) {
            slot = value;
            // Every widget in this directory declares its choice as a Q_PROPERTY
            // whose setter lands here. Writing the property back would call that
            // setter again and recurse until the stack dies, so the property is
            // only written when it is a plain dynamic one.
            if (widget->metaObject()->indexOfProperty(property) < 0) {
                widget->setProperty(property, value);
            }
            refreshStyle(widget);
            return true;
        }
    }
    qWarning().noquote() << QStringLiteral("shadcn-qt: unsupported %1 value %2")
                                .arg(QLatin1String(property), value);
    return false;
}

} // namespace detail
} // namespace shadcn_qt
