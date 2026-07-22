// SelectionInspector: selected-children count and selection mutation ops.
// Count is kept live via state-changed:selected events.
#pragma once

#include "InspectorSection.h"

#include <QVariantList>

namespace a11y {

class SelectionInspector : public InspectorSection
{
    Q_OBJECT
    Q_PROPERTY(int selectedCount READ selectedCount NOTIFY selectionChanged)
    // Selectable children [{index, name, selected}], capped at 50.
    Q_PROPERTY(QVariantList children READ children NOTIFY selectionChanged)
    Q_PROPERTY(bool multiselectable READ multiselectable NOTIFY selectionChanged)

public:
    explicit SelectionInspector(QObject *parent = nullptr) : InspectorSection(parent) {}

    void setAccessible(const AtspiHandle &h) override
    {
        m_acc = h;
        setAvailable(m_acc.isValid() && atspi_accessible_is_selection(m_acc.get()));
        resync();
    }

    void handleEvent(const A11yEvent &e) override;

    int selectedCount() const { return m_selectedCount; }
    QVariantList children() const;
    bool multiselectable() const;

    Q_INVOKABLE bool selectChild(int childIndex);
    Q_INVOKABLE bool deselectChild(int childIndex);
    Q_INVOKABLE bool selectAll();
    Q_INVOKABLE bool clearSelection();

signals:
    void selectionChanged();

private:
    void resync();

    int m_selectedCount = 0;
};

} // namespace a11y
