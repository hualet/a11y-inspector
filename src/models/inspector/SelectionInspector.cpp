#include "SelectionInspector.h"

#include "AtspiUtils.h"
#include "AtspiCore/AtspiEventListener.h"

namespace a11y {

void SelectionInspector::handleEvent(const A11yEvent &e)
{
    if (!forMe(e.source))
        return;
    if (e.type == QStringLiteral("object:state-changed") &&
        e.detail == QStringLiteral("selected"))
        resync();
}

void SelectionInspector::resync()
{
    m_selectedCount = 0;
    if (available()) {
        AtspiSelection *s = atspi_accessible_get_selection_iface(m_acc.get());
        if (s) {
            gint n = 0;
            atspiCall([&](GError **e) { n = atspi_selection_get_n_selected_children(s, e); return true; });
            m_selectedCount = n;
            g_object_unref(s);
        }
    }
    emit selectionChanged();
}

bool SelectionInspector::selectChild(int childIndex)
{
    if (!available())
        return false;
    AtspiSelection *s = atspi_accessible_get_selection_iface(m_acc.get());
    bool ok = atspiCall([&](GError **e) { return atspi_selection_select_child(s, childIndex, e); });
    g_object_unref(s);
    resync();
    return ok;
}

bool SelectionInspector::deselectChild(int childIndex)
{
    if (!available())
        return false;
    AtspiSelection *s = atspi_accessible_get_selection_iface(m_acc.get());
    bool ok = atspiCall([&](GError **e) { return atspi_selection_deselect_child(s, childIndex, e); });
    g_object_unref(s);
    resync();
    return ok;
}

bool SelectionInspector::selectAll()
{
    if (!available())
        return false;
    AtspiSelection *s = atspi_accessible_get_selection_iface(m_acc.get());
    bool ok = atspiCall([&](GError **e) { return atspi_selection_select_all(s, e); });
    g_object_unref(s);
    resync();
    return ok;
}

bool SelectionInspector::clearSelection()
{
    if (!available())
        return false;
    AtspiSelection *s = atspi_accessible_get_selection_iface(m_acc.get());
    bool ok = atspiCall([&](GError **e) { return atspi_selection_clear_selection(s, e); });
    g_object_unref(s);
    resync();
    return ok;
}

} // namespace a11y
