#include "AccessibleInspector.h"

#include "AtspiUtils.h"
#include "AtspiCore/AtspiEventListener.h"

namespace a11y {

void AccessibleInspector::setAccessible(const AtspiHandle &h)
{
    m_acc = h;
    setAvailable(m_acc.isValid());
    emit accessibleChanged();
}

void AccessibleInspector::handleEvent(const A11yEvent &e)
{
    if (!forMe(e.source))
        return;
    if (e.type == QStringLiteral("object:state-changed") ||
        (e.type == QStringLiteral("object:property-change") &&
         (e.detail == QStringLiteral("accessible-name") ||
          e.detail == QStringLiteral("accessible-description") ||
          e.detail == QStringLiteral("accessible-role")))) {
        emit accessibleChanged();
    }
}

QStringList AccessibleInspector::states() const
{
    if (!m_acc.isValid())
        return {};
    AtspiStateSet *set = atspi_accessible_get_state_set(m_acc.get());
    if (!set)
        return {};
    GArray *arr = atspi_state_set_get_states(set);
    QStringList out;
    if (arr) {
        for (guint i = 0; i < arr->len; ++i)
            out << stateName(g_array_index(arr, AtspiStateType, i));
        g_array_free(arr, true);
    }
    g_object_unref(set);
    return out;
}

QStringList AccessibleInspector::attributes() const
{
    if (!m_acc.isValid())
        return {};
    GHashTable *ht = nullptr;
    atspiCall([&](GError **e) { ht = atspi_accessible_get_attributes(m_acc.get(), e); return true; });
    if (!ht)
        return {};
    QStringList out;
    GHashTableIter iter;
    gpointer k, v;
    g_hash_table_iter_init(&iter, ht);
    while (g_hash_table_iter_next(&iter, &k, &v))
        out << QStringLiteral("%1:%2").arg(QString::fromUtf8((const char *)k),
                                           QString::fromUtf8((const char *)v));
    g_hash_table_destroy(ht);
    return out;
}

QVariantList AccessibleInspector::relations() const
{
    if (!m_acc.isValid())
        return {};
    GArray *arr = nullptr;
    atspiCall([&](GError **e) { arr = atspi_accessible_get_relation_set(m_acc.get(), e); return true; });
    if (!arr)
        return {};
    QVariantList out;
    for (guint i = 0; i < arr->len; ++i) {
        AtspiRelation *r = g_array_index(arr, AtspiRelation *, i);
        if (!r)
            continue;
        AtspiRelationType rt = atspi_relation_get_relation_type(r);
        gint n = atspi_relation_get_n_targets(r);
        QVariantList targets;
        for (gint j = 0; j < n; ++j) {
            AtspiAccessible *t = atspi_relation_get_target(r, j);
            if (t) {
                gchar *nm = nullptr;
                GError *err = nullptr;
                nm = atspi_accessible_get_name(t, &err);
                if (err)
                    g_error_free(err);
                AtspiHandle th(t, false /* take over the get_target ref */);
                targets << QVariantMap{
                    {"name", nm ? QString::fromUtf8(nm) : QStringLiteral("<unnamed>")},
                    {"handle", QVariant::fromValue(th)}};
                if (nm)
                    g_free(nm);
            }
        }
        out << QVariantMap{{"type", relationName(rt)}, {"targets", targets}};
        g_object_unref(r);
    }
    g_array_free(arr, true);
    return out;
}

QString AccessibleInspector::helpText() const
{
    if (!m_acc.isValid())
        return {};
    gchar *s = nullptr;
    atspiCall([&](GError **e) { s = atspi_accessible_get_help_text(m_acc.get(), e); return true; });
    return takeGChar(s);
}

QString AccessibleInspector::locale() const
{
    if (!m_acc.isValid())
        return {};
    const gchar *s = nullptr;
    atspiCall([&](GError **e) { s = atspi_accessible_get_object_locale(m_acc.get(), e); return s != nullptr; });
    return s ? QString::fromUtf8(s) : QString();
}

QString AccessibleInspector::accessibleId() const
{
    if (!m_acc.isValid())
        return {};
    gchar *s = nullptr;
    atspiCall([&](GError **e) { s = atspi_accessible_get_accessible_id(m_acc.get(), e); return true; });
    return takeGChar(s);
}

} // namespace a11y
