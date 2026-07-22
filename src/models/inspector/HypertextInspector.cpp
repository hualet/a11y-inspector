#include "HypertextInspector.h"

#include "AtspiUtils.h"

namespace a11y {

QVariantList HypertextInspector::links() const
{
    QVariantList out;
    if (!available())
        return out;
    AtspiHypertext *ht = atspi_accessible_get_hypertext_iface(m_acc.get());
    if (!ht)
        return out;
    gint n = 0;
    atspiCall([&](GError **e) { n = atspi_hypertext_get_n_links(ht, e); return true; });
    for (gint i = 0; i < n; ++i) {
        AtspiHyperlink *hl = nullptr;
        atspiCall([&](GError **e) { hl = atspi_hypertext_get_link(ht, i, e); return true; });
        if (!hl)
            continue;
        QVariantMap link;
        gint start = 0, end = 0, anchors = 0;
        atspiCall([&](GError **e) { start = atspi_hyperlink_get_start_index(hl, e); return true; });
        atspiCall([&](GError **e) { end = atspi_hyperlink_get_end_index(hl, e); return true; });
        atspiCall([&](GError **e) { anchors = atspi_hyperlink_get_n_anchors(hl, e); return true; });
        link[QStringLiteral("startIndex")] = start;
        link[QStringLiteral("endIndex")] = end;
        gchar *uri = nullptr;
        atspiCall([&](GError **e) { uri = atspi_hyperlink_get_uri(hl, 0, e); return true; });
        link[QStringLiteral("uri")] = takeGChar(uri);
        AtspiAccessible *obj = nullptr;
        atspiCall([&](GError **e) { obj = atspi_hyperlink_get_object(hl, 0, e); return true; });
        if (obj) {
            AtspiHandle h(obj, false /* take over the get_object ref */);
            link[QStringLiteral("name")] = h.name();
            link[QStringLiteral("handle")] = QVariant::fromValue(h);
        }
        link[QStringLiteral("anchors")] = anchors;
        out << link;
        g_object_unref(hl);
    }
    g_object_unref(ht);
    return out;
}

} // namespace a11y
