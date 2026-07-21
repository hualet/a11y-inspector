#include "AtspiHandle.h"

#include <QByteArray>
#include <QList>

namespace a11y {

namespace {
// Run fn with a fresh GError and free it. Returns true on success.
template <typename F>
bool noErr(F &&f)
{
    GError *err = nullptr;
    f(&err);
    if (err) {
        g_error_free(err);
        return false;
    }
    return true;
}

QString takeGChar(gchar *s)
{
    if (!s)
        return {};
    QString q = QString::fromUtf8(s);
    g_free(s);
    return q;
}
} // namespace

QString AtspiHandle::name() const
{
    if (!m_acc)
        return {};
    gchar *s = nullptr;
    noErr([&](GError **e) { s = atspi_accessible_get_name(m_acc, e); });
    return takeGChar(s);
}

QString AtspiHandle::description() const
{
    if (!m_acc)
        return {};
    gchar *s = nullptr;
    noErr([&](GError **e) { s = atspi_accessible_get_description(m_acc, e); });
    return takeGChar(s);
}

QString AtspiHandle::roleName() const
{
    if (!m_acc)
        return {};
    gchar *s = nullptr;
    noErr([&](GError **e) { s = atspi_accessible_get_role_name(m_acc, e); });
    return takeGChar(s);
}

QString AtspiHandle::localizedRoleName() const
{
    if (!m_acc)
        return {};
    gchar *s = nullptr;
    noErr([&](GError **e) { s = atspi_accessible_get_localized_role_name(m_acc, e); });
    return takeGChar(s);
}

AtspiRole AtspiHandle::role() const
{
    if (!m_acc)
        return ATSPI_ROLE_INVALID;
    AtspiRole r = ATSPI_ROLE_INVALID;
    noErr([&](GError **e) { r = atspi_accessible_get_role(m_acc, e); });
    return r;
}

gint AtspiHandle::childCount() const
{
    if (!m_acc)
        return 0;
    gint c = 0;
    noErr([&](GError **e) { c = atspi_accessible_get_child_count(m_acc, e); });
    return c;
}

AtspiHandle AtspiHandle::parent() const
{
    if (!m_acc)
        return {};
    AtspiAccessible *p = nullptr;
    noErr([&](GError **e) { p = atspi_accessible_get_parent(m_acc, e); });
    return AtspiHandle(p); // AtspiHandle takes ownership (no addRef)
}

gint AtspiHandle::indexInParent() const
{
    if (!m_acc)
        return -1;
    gint i = -1;
    noErr([&](GError **e) { i = atspi_accessible_get_index_in_parent(m_acc, e); });
    return i;
}

AtspiHandle AtspiHandle::childAt(gint index) const
{
    if (!m_acc)
        return {};
    AtspiAccessible *c = nullptr;
    noErr([&](GError **e) { c = atspi_accessible_get_child_at_index(m_acc, index, e); });
    return AtspiHandle(c);
}

bool AtspiHandle::isApplication() const
{
    return m_acc && atspi_accessible_is_application(m_acc);
}

qint32 AtspiHandle::processId() const
{
    if (!m_acc)
        return -1;
    guint pid = 0;
    noErr([&](GError **e) { pid = atspi_accessible_get_process_id(m_acc, e); });
    return pid == 0 ? -1 : qint32(pid);
}

// Walk up to the desktop root collecting child indices. Used as a stable key
// for matching incoming AT-SPI events to model rows.
QString AtspiHandle::indexPath() const
{
    if (!m_acc)
        return {};
    QList<int> path;
    AtspiHandle cur(*this);
    while (cur.isValid()) {
        AtspiHandle p = cur.parent();
        if (!p.isValid())
            break; // reached desktop or top
        int idx = cur.indexInParent();
        if (idx < 0)
            return {};
        path.prepend(idx);
        cur = p;
    }
    // Render as dotted path "0.1.2".
    QString out;
    for (int i : path) {
        if (!out.isEmpty())
            out += QLatin1Char('.');
        out += QString::number(i);
    }
    return out;
}

} // namespace a11y
