#include "AtspiBridge.h"
#include "AtspiEventListener.h"

#include <QTimer>
#include <QCoreApplication>
#include <QDebug>

#include <glib.h>

namespace a11y {

AtspiBridge::AtspiBridge(QObject *parent)
    : QObject(parent)
    , m_selfPid(QCoreApplication::applicationPid())
{
}

AtspiBridge::~AtspiBridge()
{
    delete m_listener;
    m_listener = nullptr;
    // libatspi keeps the bus connection; let atspi_exit clean up on process
    // teardown. Calling atspi_exit() here can race with pending event delivery.
}

bool AtspiBridge::initialize()
{
    if (atspi_init() != 0) {
        qWarning() << "atspi_init() failed; is at-spi2-registryd running?";
        return false;
    }

    // Bind AT-SPI's main context to the GLib default context, then pump that
    // context from the Qt event loop. Events fire on the Qt main thread, so
    // we can emit Qt signals directly from callbacks.
    atspi_set_main_context(g_main_context_default());

    // Stamp our PID into the desktop description so isSelfApp can recognize us.
    AtspiHandle desktop(atspi_get_desktop(0));
    if (desktop.isValid()) {
        // atspi doesn't expose a setter for description; we keep the pid in
        // memory and match against atspi_accessible_get_process_id instead.
    }

    m_listener = new EventListener(this);
    m_listener->registerBuiltinListeners();

    m_pumpTimer = new QTimer(this);
    m_pumpTimer->setTimerType(Qt::PreciseTimer);
    m_pumpTimer->setInterval(0);
    connect(m_pumpTimer, &QTimer::timeout, this, &AtspiBridge::pumpGlib);
    m_pumpTimer->start();
    return true;
}

void AtspiBridge::pumpGlib()
{
    // Run pending GLib sources (atspi D-Bus watches) without blocking.
    GMainContext *ctx = g_main_context_default();
    while (g_main_context_pending(ctx))
        g_main_context_iteration(ctx, false);
}

AtspiHandle AtspiBridge::desktop() const
{
    return AtspiHandle(atspi_get_desktop(0));
}

bool AtspiBridge::isSelfApp(const AtspiHandle &acc) const
{
    if (!acc.isValid())
        return false;
    return acc.processId() == m_selfPid;
}

} // namespace a11y
