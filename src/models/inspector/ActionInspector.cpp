#include "ActionInspector.h"

#include "AtspiUtils.h"

namespace a11y {

QVariantList ActionInspector::actions() const
{
    if (!available())
        return {};
    AtspiAction *a = atspi_accessible_get_action_iface(m_acc.get());
    if (!a)
        return {};
    gint n = 0;
    atspiCall([&](GError **e) { n = atspi_action_get_n_actions(a, e); return true; });
    QVariantList out;
    for (gint i = 0; i < n; ++i) {
        gchar *name = nullptr, *desc = nullptr, *kb = nullptr;
        atspiCall([&](GError **e) { name = atspi_action_get_action_name(a, i, e); return true; });
        atspiCall([&](GError **e) { desc = atspi_action_get_action_description(a, i, e); return true; });
        atspiCall([&](GError **e) { kb = atspi_action_get_key_binding(a, i, e); return true; });
        out << QVariantMap{{"name", takeGChar(name)},
                           {"description", takeGChar(desc)},
                           {"keyBinding", takeGChar(kb)}};
    }
    g_object_unref(a);
    return out;
}

bool ActionInspector::invoke(int index)
{
    if (!available())
        return false;
    AtspiAction *a = atspi_accessible_get_action_iface(m_acc.get());
    if (!a)
        return false;
    bool ok = atspiCall([&](GError **e) { return atspi_action_do_action(a, index, e); });
    g_object_unref(a);
    return ok;
}

} // namespace a11y
