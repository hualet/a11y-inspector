#include "TableInspector.h"

#include "AtspiUtils.h"

namespace a11y {

namespace {

// Fetch an AtspiTable* for the current accessible, or nullptr.
AtspiTable *tableIface(const AtspiHandle &acc)
{
    return acc.isValid() ? atspi_accessible_get_table_iface(acc.get()) : nullptr;
}

qint32 countImpl(const AtspiHandle &acc, gint (*fn)(AtspiTable *, GError **))
{
    if (!acc.isValid())
        return 0;
    AtspiTable *t = tableIface(acc);
    if (!t)
        return 0;
    gint n = 0;
    atspiCall([&](GError **e) { n = fn(t, e); return true; });
    g_object_unref(t);
    return n;
}

QString accessibleNameImpl(const AtspiHandle &h)
{
    return h.isValid() ? h.name() : QString();
}

} // namespace

int TableInspector::rowCount() const
{
    return countImpl(m_acc, atspi_table_get_n_rows);
}

int TableInspector::columnCount() const
{
    return countImpl(m_acc, atspi_table_get_n_columns);
}

int TableInspector::selectedRowCount() const
{
    return countImpl(m_acc, atspi_table_get_n_selected_rows);
}

int TableInspector::selectedColumnCount() const
{
    return countImpl(m_acc, atspi_table_get_n_selected_columns);
}

QString TableInspector::captionName() const
{
    if (!available())
        return {};
    AtspiTable *t = tableIface(m_acc);
    if (!t)
        return {};
    AtspiAccessible *c = nullptr;
    atspiCall([&](GError **e) { c = atspi_table_get_caption(t, e); return true; });
    g_object_unref(t);
    AtspiHandle h(c, false);
    return accessibleNameImpl(h);
}

QString TableInspector::summaryName() const
{
    if (!available())
        return {};
    AtspiTable *t = tableIface(m_acc);
    if (!t)
        return {};
    AtspiAccessible *s = nullptr;
    atspiCall([&](GError **e) { s = atspi_table_get_summary(t, e); return true; });
    g_object_unref(t);
    AtspiHandle h(s, false);
    return accessibleNameImpl(h);
}

QVariantMap TableInspector::headerInfo(int row, int column) const
{
    QVariantMap out;
    if (!available())
        return out;
    AtspiTable *t = tableIface(m_acc);
    if (!t)
        return out;
    AtspiAccessible *rh = nullptr;
    atspiCall([&](GError **e) { rh = atspi_table_get_row_header(t, row, e); return true; });
    if (rh) {
        AtspiHandle h(rh, false);
        out[QStringLiteral("rowName")] = h.name();
        out[QStringLiteral("rowHandle")] = QVariant::fromValue(h);
    }
    AtspiAccessible *ch = nullptr;
    atspiCall([&](GError **e) { ch = atspi_table_get_column_header(t, column, e); return true; });
    if (ch) {
        AtspiHandle h(ch, false);
        out[QStringLiteral("columnName")] = h.name();
        out[QStringLiteral("columnHandle")] = QVariant::fromValue(h);
    }
    g_object_unref(t);
    return out;
}

} // namespace a11y
