#include "TableCellInspector.h"

#include "AtspiUtils.h"

namespace a11y {

void TableCellInspector::resync()
{
    m_row = m_column = -1;
    m_rowSpan = m_columnSpan = 0;
    m_rowHeaders.clear();
    m_columnHeaders.clear();
    if (available()) {
        AtspiTableCell *c = atspi_accessible_get_table_cell(m_acc.get());
        if (c) {
            gint row = -1, col = -1;
            atspiCall([&](GError **e) { return atspi_table_cell_get_position(c, &row, &col, e); });
            m_row = row;
            m_column = col;
            gint rs = 0, cs = 0;
            atspiCall([&](GError **e) { rs = atspi_table_cell_get_row_span(c, e); return true; });
            atspiCall([&](GError **e) { cs = atspi_table_cell_get_column_span(c, e); return true; });
            m_rowSpan = rs;
            m_columnSpan = cs;
            GPtrArray *rh = nullptr;
            atspiCall([&](GError **e) { rh = atspi_table_cell_get_row_header_cells(c, e); return true; });
            m_rowHeaders = headerCells(rh);
            GPtrArray *ch = nullptr;
            atspiCall([&](GError **e) { ch = atspi_table_cell_get_column_header_cells(c, e); return true; });
            m_columnHeaders = headerCells(ch);
            g_object_unref(c);
        }
    }
    emit cellChanged();
}

QVariantList TableCellInspector::headerCells(GPtrArray *arr) const
{
    QVariantList out;
    if (!arr)
        return out;
    for (guint i = 0; i < arr->len; ++i) {
        AtspiAccessible *a = (AtspiAccessible *) g_ptr_array_index(arr, i);
        if (!a)
            continue;
        AtspiHandle h(a, false /* take over the array's ref */);
        out << QVariantMap{{"name", h.name()}, {"handle", QVariant::fromValue(h)}};
    }
    g_ptr_array_unref(arr);
    return out;
}

QVariantMap TableCellInspector::tableInfo() const
{
    QVariantMap out;
    if (!available())
        return out;
    AtspiTableCell *c = atspi_accessible_get_table_cell(m_acc.get());
    if (!c)
        return out;
    AtspiAccessible *t = nullptr;
    atspiCall([&](GError **e) { t = atspi_table_cell_get_table(c, e); return true; });
    if (t) {
        AtspiHandle h(t, false);
        out[QStringLiteral("name")] = h.name();
        out[QStringLiteral("handle")] = QVariant::fromValue(h);
    }
    g_object_unref(c);
    return out;
}

} // namespace a11y
