// EventListener: registers for the AT-SPI events the tree/model/inspector
// care about and re-emits them as Qt signals. All callbacks fire on the Qt
// main thread thanks to AtspiBridge's GLib-context pump.
#pragma once

#include <QObject>
#include <QHash>
#include <QVariant>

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

signals:
    // Emitted for every registered event. type/detail split per AT-SPI rules.
    void event(const a11y::A11yEvent &e);

private:
    static void onEvent(AtspiEvent *event, void *user_data);

    // Maps event name -> AT-SPI owned AtspiEventListener* (we hold a ref so we
    // can deregister on shutdown). These are C GObject pointers, NOT our class.
    QHash<QString, AtspiEventListener *> m_listeners;
};

} // namespace a11y

Q_DECLARE_METATYPE(a11y::A11yEvent)
