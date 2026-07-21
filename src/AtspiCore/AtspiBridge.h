// AtspiBridge: owns libatspi lifecycle and bridges the GLib main context into
// the Qt event loop so AT-SPI events dispatch on the Qt main thread.
#pragma once

#include <QObject>
#include <QTimer>

#include "AtspiHandle.h"

namespace a11y {

class EventListener;

class AtspiBridge : public QObject
{
    Q_OBJECT
public:
    explicit AtspiBridge(QObject *parent = nullptr);
    ~AtspiBridge() override;

    // Initialize libatspi and start the GLib-context pump. Returns false if
    // atspi_init failed.
    bool initialize();

    // Desktop root accessible.
    AtspiHandle desktop() const;

    // Owned event listener. Exposed so models can connect to its signals.
    EventListener *eventListener() const { return m_listener; }

    // PID of this process, stamped into the desktop description at startup so
    // we can recognize and ignore our own accessibles (avoid self-recursion).
    qint32 selfPid() const { return m_selfPid; }
    bool isSelfApp(const AtspiHandle &acc) const;

private:
    // Pump the default GLib main context. Called by a 0ms timer.
    void pumpGlib();

    qint32 m_selfPid = 0;
    QTimer *m_pumpTimer = nullptr;
    EventListener *m_listener = nullptr;
};

} // namespace a11y
