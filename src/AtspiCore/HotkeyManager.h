// HotkeyManager: global "inspect" keystrokes via AT-SPI keystroke listeners
// (inspect under pointer / inspect last focused) plus passive last-focused
// tracking. All callbacks fire on the Qt main thread via the bridge's GLib
// context pump.
//
// X11-only: at-spi2 keystroke snooping does not work on Wayland sessions —
// registration may succeed there but the listeners never fire.
#pragma once

#include <QObject>
#include <QList>
#include <QVariant>

#include "AtspiHandle.h"

#include <atspi/atspi.h>

namespace a11y {

class AtspiBridge;
struct A11yEvent;

class HotkeyManager : public QObject
{
    Q_OBJECT
public:
    explicit HotkeyManager(AtspiBridge *bridge, QObject *parent = nullptr);
    ~HotkeyManager() override;

    // Deepest accessible at the current pointer position (physical screen
    // coordinates), resolved on demand. Invalid QVariant when nothing is hit.
    Q_INVOKABLE QVariant accessibleUnderPointer() const;
    // Last accessible that gained keyboard focus (tracked passively from
    // object:state-changed:focused events). Invalid QVariant until something
    // focuses.
    Q_INVOKABLE QVariant lastFocused() const;

signals:
    void inspectUnderPointerRequested();
    void inspectLastFocusedRequested();

private:
    static gboolean onKeystroke(AtspiDeviceEvent *stroke, void *user_data);
    void registerHotkeys();
    void onEvent(const a11y::A11yEvent &e);

    AtspiBridge *m_bridge = nullptr;
    AtspiHandle m_lastFocused;
    QList<AtspiDeviceListener *> m_deviceListeners;
};

} // namespace a11y
