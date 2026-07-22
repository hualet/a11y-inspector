#include "ImageInspector.h"

#include "AtspiUtils.h"

namespace a11y {

void ImageInspector::resync()
{
    m_extents = {};
    if (available()) {
        AtspiImage *i = atspi_accessible_get_image_iface(m_acc.get());
        if (i) {
            AtspiRect *r = nullptr;
            atspiCall([&](GError **e) { r = atspi_image_get_image_extents(i, ATSPI_COORD_TYPE_SCREEN, e); return true; });
            if (r) {
                m_extents = QRectF(r->x, r->y, r->width, r->height);
                g_boxed_free(ATSPI_TYPE_RECT, r);
            }
            g_object_unref(i);
        }
    }
    emit imageChanged();
}

QString ImageInspector::description() const
{
    if (!available())
        return {};
    AtspiImage *i = atspi_accessible_get_image_iface(m_acc.get());
    if (!i)
        return {};
    gchar *s = nullptr;
    atspiCall([&](GError **e) { s = atspi_image_get_image_description(i, e); return true; });
    g_object_unref(i);
    return takeGChar(s);
}

QString ImageInspector::locale() const
{
    if (!available())
        return {};
    AtspiImage *i = atspi_accessible_get_image_iface(m_acc.get());
    if (!i)
        return {};
    gchar *s = nullptr;
    atspiCall([&](GError **e) { s = atspi_image_get_image_locale(i, e); return true; });
    g_object_unref(i);
    return takeGChar(s);
}

} // namespace a11y
