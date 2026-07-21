#include "TextInspector.h"

#include "AtspiUtils.h"
#include "AtspiCore/AtspiEventListener.h"

namespace a11y {

void TextInspector::handleEvent(const A11yEvent &e)
{
    if (!forMe(e.source))
        return;
    if (e.type == QStringLiteral("object:text-caret-moved"))
        resyncCaret();
    else if (e.type.startsWith(QStringLiteral("object:text-changed")))
        resyncText();
}

void TextInspector::resyncText()
{
    m_text.clear();
    m_characterCount = 0;
    if (available()) {
        AtspiText *t = atspi_accessible_get_text_iface(m_acc.get());
        if (t) {
            gint count = 0;
            atspiCall([&](GError **e) { count = atspi_text_get_character_count(t, e); return true; });
            gchar *s = nullptr;
            atspiCall([&](GError **e) { s = atspi_text_get_text(t, 0, count, e); return true; });
            m_characterCount = count;
            m_text = takeGChar(s);
            g_object_unref(t);
        }
    }
    emit textChanged();
}

void TextInspector::resyncCaret()
{
    m_caretOffset = -1;
    if (available()) {
        AtspiText *t = atspi_accessible_get_text_iface(m_acc.get());
        if (t) {
            gint n = -1;
            atspiCall([&](GError **e) { n = atspi_text_get_caret_offset(t, e); return true; });
            m_caretOffset = n;
            g_object_unref(t);
        }
    }
    emit caretChanged();
}

QVariantMap TextInspector::attributesAt(int offset) const
{
    QVariantMap out;
    if (!available())
        return out;
    AtspiText *t = atspi_accessible_get_text_iface(m_acc.get());
    if (!t)
        return out;
    gint start = 0, end = 0;
    GHashTable *ht = nullptr;
    atspiCall([&](GError **e) { ht = atspi_text_get_text_attributes(t, offset, &start, &end, e); return true; });
    QStringList attrs;
    if (ht) {
        GHashTableIter iter;
        gpointer k, v;
        g_hash_table_iter_init(&iter, ht);
        while (g_hash_table_iter_next(&iter, &k, &v))
            attrs << QStringLiteral("%1:%2").arg(QString::fromUtf8((const char *)k),
                                                 QString::fromUtf8((const char *)v));
        g_hash_table_destroy(ht);
    }
    g_object_unref(t);
    out[QStringLiteral("start")] = start;
    out[QStringLiteral("end")] = end;
    out[QStringLiteral("attributes")] = attrs;
    return out;
}

QRectF TextInspector::rangeExtents(int start, int end) const
{
    if (!available())
        return {};
    AtspiText *t = atspi_accessible_get_text_iface(m_acc.get());
    if (!t)
        return {};
    AtspiRect *r = nullptr;
    atspiCall([&](GError **e) { r = atspi_text_get_range_extents(t, start, end, ATSPI_COORD_TYPE_SCREEN, e); return true; });
    QRectF out;
    if (r) {
        out = QRectF(r->x, r->y, r->width, r->height);
        g_boxed_free(ATSPI_TYPE_RECT, r);
    }
    g_object_unref(t);
    return out;
}

} // namespace a11y
