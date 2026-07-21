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
    m_layerName.clear();
    m_alpha = 1.0;
    if (available()) {
        AtspiComponent *c = atspi_accessible_get_component_iface(m_acc.get());
        if (c) {
            AtspiRect *r = nullptr;
            atspiCall([&](GError **e) { r = atspi_component_get_extents(c, ATSPI_COORD_TYPE_SCREEN, e); return true; });
            if (r) {
                m_extents = QRectF(r->x, r->y, r->width, r->height);
                g_boxed_free(ATSPI_TYPE_RECT, r);
            }
            AtspiComponentLayer layer = ATSPI_LAYER_INVALID;
            atspiCall([&](GError **e) { layer = atspi_component_get_layer(c, e); return true; });
            m_layerName = componentLayerName(layer);
            gdouble al = 1.0;
            atspiCall([&](GError **e) { al = atspi_component_get_alpha(c, e); return true; });
            m_alpha = al;
            g_object_unref(c);
        }
    }
    emit componentChanged();
}

} // namespace a11y
