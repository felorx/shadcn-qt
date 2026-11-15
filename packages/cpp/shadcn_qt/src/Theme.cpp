#include "shadcn_qt/Theme.h"

#include <QApplication>
#include <QFile>
#include <QString>

namespace {

bool g_resourcesInitialised = false;

} // namespace

// A static library's resource bundle is only initialised once something calls
// its init hook, so the theme loader owns that responsibility instead of
// leaving it to every application entry point.  Q_INIT_RESOURCE declares an
// extern hook, which only resolves when the call sits outside every namespace.
static void shadcnQtEnsureResources()
{
    if (g_resourcesInitialised) {
        return;
    }
    Q_INIT_RESOURCE(shadcn_qt);
    g_resourcesInitialised = true;
}

namespace shadcn_qt {

void applyTheme(QApplication* app, const QString& mode)
{
    if (!app) {
        return;
    }
    shadcnQtEnsureResources();
    const QString path = mode == QStringLiteral("dark")
        ? QStringLiteral(":/shadcn_qt/base_dark.qss")
        : QStringLiteral(":/shadcn_qt/base_light.qss");
    QFile f(path);
    if (f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        app->setStyleSheet(QString::fromUtf8(f.readAll()));
    }
}

} // namespace shadcn_qt
