// EventListener: registers for the AT-SPI events the tree/model/inspector
// care about and re-emits them as Qt signals. All callbacks fire on the Qt
// main thread thanks to AtspiBridge's GLib-context pump.
#pragma once

#include <QObject>
#include <QHash>
#include <QSet>
#include <QVariant>
#include <QDateTime>

#include "AtspiHandle.h"

#include <atspi/atspi.h>

namespace a11y {

// Normalized view of an AtspiEvent, decoupled from the GLib struct so QML/C++
// consumers don't deal with glib types. Source is kept as an AtspiHandle
// (refcounted) so it stays valid for the receiver's lifetime.
struct A11yEvent
{
    QString type;          // e.g. "object:children-changed:add"
    QString detail;        // major:minor for property-change events
    int detail1 = 0;
    int detail2 = 0;
    QVariant anyData;
    QDateTime timestamp;   // local wall-clock time the event was received
    AtspiHandle source;
    AtspiHandle sender; // event sender (may be null)
};

class EventListener : public QObject
{
    Q_OBJECT
public:
    explicit EventListener(QObject *parent = nullptr);
    ~EventListener() override;

    // Register the listeners needed by the tree (children-changed,
    // property-change:accessible-name, property-change:accessible-role).
    void registerBuiltinListeners();

    // Dynamic registration for the event monitor. `name` is any event name
    // at-spi2 accepts, from a bare class prefix ("object") down to a full
    // dotted name ("object:state-changed:focused").
    bool registerEvent(const QString &name);
    // Refuses names registered by registerBuiltinListeners (the tree and
    // inspectors depend on them); returns false in that case.
    bool deregisterEvent(const QString &name);
    QStringList registeredEvents() const { return m_listeners.keys(); }
    bool isBuiltinEvent(const QString &name) const { return m_builtin.contains(name); }

signals:
    // Emitted for every registered event. type/detail split per AT-SPI rules.
    void event(const a11y::A11yEvent &e);

private:
    static void onEvent(AtspiEvent *event, void *user_data);

    // Maps event name -> AT-SPI owned AtspiEventListener* (we hold a ref so we
    // can deregister on shutdown). These are C GObject pointers, NOT our class.
    QHash<QString, AtspiEventListener *> m_listeners;
    // Names from registerBuiltinListeners; deregisterEvent refuses these.
    QSet<QString> m_builtin;
};

} // namespace a11y

Q_DECLARE_METATYPE(a11y::A11yEvent)
