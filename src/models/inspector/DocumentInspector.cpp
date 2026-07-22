#include "DocumentInspector.h"

#include "AtspiUtils.h"

namespace a11y {

QString DocumentInspector::locale() const
{
    if (!available())
        return {};
    AtspiDocument *d = atspi_accessible_get_document_iface(m_acc.get());
    if (!d)
        return {};
    gchar *s = nullptr;
    atspiCall([&](GError **e) { s = atspi_document_get_locale(d, e); return true; });
    g_object_unref(d);
    return takeGChar(s);
}

QStringList DocumentInspector::attributes() const
{
    if (!available())
        return {};
    AtspiDocument *d = atspi_accessible_get_document_iface(m_acc.get());
    if (!d)
        return {};
    GHashTable *ht = nullptr;
    atspiCall([&](GError **e) { ht = atspi_document_get_attributes(d, e); return true; });
    g_object_unref(d);
    QStringList out;
    if (ht) {
        GHashTableIter iter;
        gpointer k, v;
        g_hash_table_iter_init(&iter, ht);
        while (g_hash_table_iter_next(&iter, &k, &v))
            out << QStringLiteral("%1:%2").arg(QString::fromUtf8((const char *)k),
                                               QString::fromUtf8((const char *)v));
        g_hash_table_destroy(ht);
    }
    return out;
}

} // namespace a11y
