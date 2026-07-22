#include "ComponentInspector.h"

#include "AtspiUtils.h"
#include "AtspiCore/AtspiEventListener.h"

namespace a11y {

void ComponentInspector::handleEvent(const A11yEvent &e)
{
    if (!forMe(e.source))
        return;
    if (e.type == QStringLiteral("object:bounds-changed") ||
        e.type == QStringLiteral("object:visible-data-changed"))
        resync();
}

void ComponentInspector::resync()
{
    m_extents = {};
    m_extentsWindow = {};
    m_extentsParent = {};
    m_layerName.clear();
    m_alpha = 1.0;
    m_zOrder = -1;
    if (available()) {
        AtspiComponent *c = atspi_accessible_get_component_iface(m_acc.get());
        if (c) {
            auto fetchRect = [&](AtspiCoordType type) -> QRectF {
                AtspiRect *r = nullptr;
                atspiCall([&](GError **e) { r = atspi_component_get_extents(c, type, e); return true; });
                QRectF out;
                if (r) {
                    out = QRectF(r->x, r->y, r->width, r->height);
                    g_boxed_free(ATSPI_TYPE_RECT, r);
                }
                return out;
            };
            m_extents = fetchRect(ATSPI_COORD_TYPE_SCREEN);
            m_extentsWindow = fetchRect(ATSPI_COORD_TYPE_WINDOW);
            m_extentsParent = fetchRect(ATSPI_COORD_TYPE_PARENT);
            AtspiComponentLayer layer = ATSPI_LAYER_INVALID;
            atspiCall([&](GError **e) { layer = atspi_component_get_layer(c, e); return true; });
            m_layerName = componentLayerName(layer);
            gdouble al = 1.0;
            atspiCall([&](GError **e) { al = atspi_component_get_alpha(c, e); return true; });
            m_alpha = al;
            gint z = -1;
            atspiCall([&](GError **e) { z = atspi_component_get_mdi_z_order(c, e); return true; });
            m_zOrder = z;
            g_object_unref(c);
        }
    }
    emit componentChanged();
}

} // namespace a11y
