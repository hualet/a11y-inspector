#include <QGuiApplication>
#include <DApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>

#include "AtspiCore/AtspiBridge.h"
#include "AtspiCore/AtspiEventListener.h"
#include "AtspiCore/HotkeyManager.h"
#include "models/AccessibleTreeModel.h"
#include "models/InterfaceInspector.h"
#include "models/EventMonitorModel.h"
#include "models/BookmarkStore.h"
#include "Highlighter.h"

int main(int argc, char *argv[])
{
    // Qt re-applies this env var via the public setter during QApplication
    // construction and warns spuriously. The policy is set explicitly below,
    // so drop the env override.
    qunsetenv("QT_SCALE_FACTOR_ROUNDING_POLICY");

    // High-DPI policy must be set before the QGuiApplication is constructed.
    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(
        Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);

    // DTK6 widgets application (provides theme/palette/translator plumbing).
    Dtk::Widget::DApplication app(argc, argv);
    app.setOrganizationName(QStringLiteral("deepin"));
    app.setApplicationName(QStringLiteral("a11y-inspector"));
    app.setApplicationVersion(QStringLiteral("0.1.0"));

    // Register the AtspiHandle metatype so it can travel through QML/model.
    qRegisterMetaType<a11y::AtspiHandle>("a11y::AtspiHandle");
    qRegisterMetaType<a11y::A11yEvent>("a11y::A11yEvent");

    a11y::AtspiBridge bridge;
    if (!bridge.initialize()) {
        qWarning("Failed to initialize AT-SPI. Make sure at-spi2-registryd is running.");
    }

    a11y::AccessibleTreeModel treeModel;
    treeModel.setBridge(&bridge);

    a11y::InterfaceInspector inspector;
    inspector.setBridge(&bridge);

    a11y::EventMonitorModel eventMonitor(&bridge);

    a11y::HotkeyManager hotkeys(&bridge);

    a11y::BookmarkStore bookmarks(&bridge);

    a11y::Highlighter highlighter;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("_bridge", &bridge);
    engine.rootContext()->setContextProperty("_treeModel", &treeModel);
    engine.rootContext()->setContextProperty("_inspector", &inspector);
    engine.rootContext()->setContextProperty("_eventMonitor", &eventMonitor);
    engine.rootContext()->setContextProperty("_hotkeys", &hotkeys);
    engine.rootContext()->setContextProperty("_bookmarks", &bookmarks);
    engine.rootContext()->setContextProperty("_highlighter", &highlighter);

    const QUrl url(QStringLiteral("qrc:/qt/qml/A11yInspector/src/qml/main.qml"));
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreated,
        &app, [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
