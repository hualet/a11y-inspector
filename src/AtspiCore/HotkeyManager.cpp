#include "HotkeyManager.h"

#include "AtspiBridge.h"
#include "AtspiEventListener.h"

#include <QCursor>
#include <QDebug>
#include <QGuiApplication>
#include <QScreen>

namespace a11y {

namespace {

// X11 keysyms for the hotkey letters (letter keysyms equal the lowercase
// ASCII code). at-spi2 keystroke listeners match on X11 keysyms.
constexpr gint kKeysymP = 0x0070; // XK_p — Ctrl+Alt+P: inspect under pointer
constexpr gint kKeysymF = 0x0066; // XK_f — Ctrl+Alt+F: inspect last focused
constexpr guint kModMask = (1u << ATSPI_MODIFIER_CONTROL) | (1u << ATSPI_MODIFIER_ALT);

enum class HotkeyId { UnderPointer, LastFocused };

// Carries the hotkey identity into the C callback; freed by the listener's
// GDestroyNotify when the listener is disposed.
struct HotkeyContext {
    HotkeyManager *self;
    HotkeyId id;
};

void destroyHotkeyContext(void *p)
{
    delete static_cast<HotkeyContext *>(p);
}

} // namespace

HotkeyManager::HotkeyManager(AtspiBridge *bridge, QObject *parent)
    : QObject(parent)
    , m_bridge(bridge)
{
    if (m_bridge && m_bridge->eventListener()) {
        connect(m_bridge->eventListener(), &EventListener::event,
                this, &HotkeyManager::onEvent);
    }
    registerHotkeys();
}

HotkeyManager::~HotkeyManager()
{
    for (AtspiDeviceListener *l : m_deviceListeners) {
        GError *err = nullptr;
        // Null key set deregisters all keys for this listener.
        atspi_deregister_keystroke_listener(l, nullptr, 0, ATSPI_KEY_PRESSED_EVENT, &err);
        if (err)
            g_error_free(err);
        g_object_unref(l); // also frees the HotkeyContext via its destroy notify
    }
}

void HotkeyManager::registerHotkeys()
{
    const struct {
        gint keysym;
        HotkeyId id;
    } defs[] = {
        {kKeysymP, HotkeyId::UnderPointer},
        {kKeysymF, HotkeyId::LastFocused},
    };
    for (const auto &d : defs) {
        auto *ctx = new HotkeyContext{this, d.id};
        AtspiDeviceListener *l = atspi_device_listener_new(
            &HotkeyManager::onKeystroke, ctx, &destroyHotkeyContext);

        AtspiKeyDefinition keyDef;
        keyDef.keycode = 0; // match by keysym, not hardware keycode
        keyDef.keysym = d.keysym;
        keyDef.keystring = nullptr;
        keyDef.modifiers = 0;
        GArray *keySet = g_array_new(FALSE, FALSE, sizeof(AtspiKeyDefinition));
        g_array_append_val(keySet, keyDef);

        GError *err = nullptr;
        atspi_register_keystroke_listener(
            l, keySet, kModMask, ATSPI_KEY_PRESSED_EVENT,
            static_cast<AtspiKeyListenerSyncType>(ATSPI_KEYLISTENER_NOSYNC |
                                                  ATSPI_KEYLISTENER_ALL_WINDOWS),
            &err);
        g_array_free(keySet, TRUE);
        if (err) {
            qWarning() << "keystroke listener registration failed:" << err->message;
            g_error_free(err);
            g_object_unref(l);
            continue;
        }
        m_deviceListeners.append(l);
    }
}

gboolean HotkeyManager::onKeystroke(AtspiDeviceEvent *, void *user_data)
{
    auto *ctx = static_cast<HotkeyContext *>(user_data);
    if (!ctx || !ctx->self)
        return FALSE;
    switch (ctx->id) {
    case HotkeyId::UnderPointer:
        emit ctx->self->inspectUnderPointerRequested();
        break;
    case HotkeyId::LastFocused:
        emit ctx->self->inspectLastFocusedRequested();
        break;
    }
    return FALSE; // nosync listener: never consume the keystroke
}

void HotkeyManager::onEvent(const A11yEvent &e)
{
    if (e.type == QLatin1String("object:state-changed:focused") && e.detail1 == 1
        && e.source.isValid() && m_bridge && !m_bridge->isSelfApp(e.source)) {
        m_lastFocused = e.source;
    }
}

QVariant HotkeyManager::accessibleUnderPointer() const
{
    if (!m_bridge)
        return {};

    // AT-SPI coordinates are physical pixels; QCursor reports logical ones.
    const QPoint pos = QCursor::pos();
    qreal dpr = 1.0;
    if (QScreen *s = QGuiApplication::screenAt(pos))
        dpr = s->devicePixelRatio();
    const gint x = gint(pos.x() * dpr);
    const gint y = gint(pos.y() * dpr);

    // Candidate frames: top-level app children whose screen extents contain
    // the point. Tiebreak by MDI z-order: at-spi2 documents higher z-order
    // components as obscuring lower ones, so the largest value is topmost.
    AtspiHandle best;
    gshort bestZ = G_MINSHORT;
    AtspiHandle desktop = m_bridge->desktop();
    const gint appCount = desktop.childCount();
    for (gint i = 0; i < appCount; ++i) {
        AtspiHandle app = desktop.childAt(i);
        if (!app.isValid() || m_bridge->isSelfApp(app))
            continue;
        const gint frameCount = app.childCount();
        for (gint j = 0; j < frameCount; ++j) {
            AtspiHandle frame = app.childAt(j);
            AtspiComponent *comp = frame.isValid()
                ? atspi_accessible_get_component_iface(frame.get())
                : nullptr;
            if (!comp)
                continue;
            GError *err = nullptr;
            AtspiRect *r = atspi_component_get_extents(comp, ATSPI_COORD_TYPE_SCREEN, &err);
            if (err) {
                g_error_free(err);
                err = nullptr;
            }
            bool contains = false;
            if (r) {
                contains = x >= r->x && x < r->x + r->width
                    && y >= r->y && y < r->y + r->height;
                g_boxed_free(ATSPI_TYPE_RECT, r);
            }
            if (contains) {
                GError *zerr = nullptr;
                const gshort z = atspi_component_get_mdi_z_order(comp, &zerr);
                if (zerr)
                    g_error_free(zerr);
                if (!best.isValid() || z >= bestZ) {
                    bestZ = z;
                    best = frame;
                }
            }
            g_object_unref(comp);
        }
    }
    if (!best.isValid())
        return {};

    // Descend from the winning frame to the deepest child at the point.
    AtspiHandle cur = best;
    for (int depth = 0; depth < 32; ++depth) {
        AtspiComponent *comp = atspi_accessible_get_component_iface(cur.get());
        if (!comp)
            break;
        GError *err = nullptr;
        AtspiAccessible *hit = atspi_component_get_accessible_at_point(
            comp, x, y, ATSPI_COORD_TYPE_SCREEN, &err);
        g_object_unref(comp);
        if (err) {
            g_error_free(err);
            break;
        }
        if (!hit)
            break;
        AtspiHandle next(hit, false); // transfer-full: take ownership
        if (next.get() == cur.get())
            break;
        cur = std::move(next);
    }
    return cur.isValid() ? QVariant::fromValue(cur) : QVariant();
}

QVariant HotkeyManager::lastFocused() const
{
    return m_lastFocused.isValid() ? QVariant::fromValue(m_lastFocused) : QVariant();
}

} // namespace a11y
