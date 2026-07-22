// TableInspector: table dimensions, selection counts, caption/summary and
// per-row/column header lookup.
#pragma once

#include "InspectorSection.h"

#include <QVariantMap>

namespace a11y {

class TableInspector : public InspectorSection
{
    Q_OBJECT
    Q_PROPERTY(int rowCount READ rowCount NOTIFY tableChanged)
    Q_PROPERTY(int columnCount READ columnCount NOTIFY tableChanged)
    Q_PROPERTY(int selectedRowCount READ selectedRowCount NOTIFY tableChanged)
    Q_PROPERTY(int selectedColumnCount READ selectedColumnCount NOTIFY tableChanged)
    Q_PROPERTY(QString captionName READ captionName NOTIFY tableChanged)
    Q_PROPERTY(QString summaryName READ summaryName NOTIFY tableChanged)

public:
    explicit TableInspector(QObject *parent = nullptr) : InspectorSection(parent) {}

    void setAccessible(const AtspiHandle &h) override
    {
        m_acc = h;
        setAvailable(m_acc.isValid() && atspi_accessible_is_table(m_acc.get()));
        emit tableChanged();
    }

    int rowCount() const;
    int columnCount() const;
    int selectedRowCount() const;
    int selectedColumnCount() const;
    QString captionName() const;
    QString summaryName() const;

    // {rowName, rowHandle, columnName, columnHandle} — headers may be empty.
    Q_INVOKABLE QVariantMap headerInfo(int row, int column) const;

signals:
    void tableChanged();
};

} // namespace a11y
