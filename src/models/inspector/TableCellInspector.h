// TableCellInspector: position/span of a cell plus its header cells and
// owning table, all jumpable.
#pragma once

#include "InspectorSection.h"

#include <QVariantList>
#include <QVariantMap>

namespace a11y {

class TableCellInspector : public InspectorSection
{
    Q_OBJECT
    Q_PROPERTY(int row READ row NOTIFY cellChanged)
    Q_PROPERTY(int column READ column NOTIFY cellChanged)
    Q_PROPERTY(int rowSpan READ rowSpan NOTIFY cellChanged)
    Q_PROPERTY(int columnSpan READ columnSpan NOTIFY cellChanged)
    // [{name, handle}]
    Q_PROPERTY(QVariantList rowHeaders READ rowHeaders NOTIFY cellChanged)
    Q_PROPERTY(QVariantList columnHeaders READ columnHeaders NOTIFY cellChanged)

public:
    explicit TableCellInspector(QObject *parent = nullptr) : InspectorSection(parent) {}

    void setAccessible(const AtspiHandle &h) override
    {
        m_acc = h;
        setAvailable(m_acc.isValid() && atspi_accessible_is_table_cell(m_acc.get()));
        resync();
    }

    int row() const { return m_row; }
    int column() const { return m_column; }
    int rowSpan() const { return m_rowSpan; }
    int columnSpan() const { return m_columnSpan; }
    QVariantList rowHeaders() const { return m_rowHeaders; }
    QVariantList columnHeaders() const { return m_columnHeaders; }

    // Owning table as {name, handle}; empty when unavailable.
    Q_INVOKABLE QVariantMap tableInfo() const;

signals:
    void cellChanged();

private:
    void resync();
    QVariantList headerCells(GPtrArray *arr) const;

    int m_row = -1;
    int m_column = -1;
    int m_rowSpan = 0;
    int m_columnSpan = 0;
    QVariantList m_rowHeaders;
    QVariantList m_columnHeaders;
};

} // namespace a11y
