#include "AtspiEventListener.h"

#include <QDebug>

namespace a11y {

namespace {
// Parse an AT-SPI event type string into (major type, detail).
// Examples:
//   "object:children-changed:add"  -> type="object:children-changed:add", detail=""
//   "object:property-change:accessible-name" -> type="object:property-change", detail="accessible-name"
// We keep the full dotted string as `type` for tree listeners that register
// for the full form, and also expose detail for property-change routing.
void splitType(const char *raw, QString &type, QString &detail)
{
    QString s = QString::fromUtf8(raw ? raw : "");
    // property-change events carry their attribute in the 4th segment.
    static const QString prop = QStringLiteral("object:property-change");
    if (s.startsWith(prop + QLatin1Char(':'))) {
        type = prop;
        detail = s.mid(prop.size() + 1);
    } else {
        type = s;
    }
}
} // namespace

EventListener::EventListener(QObject *parent)
    : QObject(parent)
{
    qRegisterMetaType<a11y::A11yEvent>("a11y::A11yEvent");
}

EventListener::~EventListener()
{
    for (auto it = m_listeners.begin(); it != m_listeners.end(); ++it) {
        GError *err = nullptr;
        atspi_event_listener_deregister(it.value(), it.key().toUtf8().constData(), &err);
        if (err)
            g_error_free(err);
        g_object_unref(it.value());
    }
}

void EventListener::registerBuiltinListeners()
{
    // Children-changed covers both add and remove (detail1 sign).
    const QStringList events = {
        QStringLiteral("object:children-changed"),
        QStringLiteral("object:property-change:accessible-name"),
        QStringLiteral("object:property-change:accessible-role"),
        QStringLiteral("object:property-change:accessible-description"),
        QStringLiteral("object:state-changed"),
        QStringLiteral("object:bounds-changed"),
        QStringLiteral("object:property-change:accessible-value"),
        QStringLiteral("object:value-changed"),
        QStringLiteral("object:visible-data-changed"),
    };
    for (const QString &e : events) {
        if (registerEvent(e))
            m_builtin.insert(e);
    }
}

bool EventListener::registerEvent(const QString &name)
{
    if (name.isEmpty() || m_listeners.contains(name))
        return true;
    // atspi_event_listener_new returns a fresh AtspiEventListener GObject
    // (refcount 1, owned by us). We register it then keep the ref so we
    // can deregister in the destructor / deregisterEvent.
    AtspiEventListener *l = atspi_event_listener_new(
        &EventListener::onEvent, this, nullptr);
    GError *err = nullptr;
    atspi_event_listener_register(l, name.toUtf8().constData(), &err);
    if (err) {
        qWarning() << "atspi register" << name << "failed:" << err->message;
        g_error_free(err);
        g_object_unref(l);
        return false;
    }
    m_listeners.insert(name, l);
    return true;
}

bool EventListener::deregisterEvent(const QString &name)
{
    if (m_builtin.contains(name)) {
        qWarning() << "refusing to deregister builtin event" << name;
        return false;
    }
    AtspiEventListener *l = m_listeners.take(name);
    if (!l)
        return false;
    GError *err = nullptr;
    atspi_event_listener_deregister(l, name.toUtf8().constData(), &err);
    if (err) {
        qWarning() << "atspi deregister" << name << "failed:" << err->message;
        g_error_free(err);
    }
    g_object_unref(l);
    return true;
}

void EventListener::onEvent(AtspiEvent *event, void *user_data)
{
    auto *self = static_cast<EventListener *>(user_data);
    if (!event || !event->source)
        return;

    A11yEvent e;
    splitType(event->type, e.type, e.detail);
    e.detail1 = event->detail1;
    e.detail2 = event->detail2;
    e.timestamp = QDateTime::currentDateTime();
    if (G_VALUE_HOLDS(&event->any_data, G_TYPE_STRING)) {
        const gchar *s = g_value_get_string(&event->any_data);
        if (s)
            e.anyData = QString::fromUtf8(s);
    }

    e.source = AtspiHandle(event->source, true);
    if (event->sender)
        e.sender = AtspiHandle(event->sender, true);

    emit self->event(e);
}

} // namespace a11y
