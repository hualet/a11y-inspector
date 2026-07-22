// HypertextInspector: hyperlinks inside text content — char ranges, anchors
// with URIs and jump-to-target handles.
#pragma once

#include "InspectorSection.h"

#include <QVariantList>

namespace a11y {

class HypertextInspector : public InspectorSection
{
    Q_OBJECT
    // [{startIndex, endIndex, name, uri, handle}]
    Q_PROPERTY(QVariantList links READ links NOTIFY hypertextChanged)

public:
    explicit HypertextInspector(QObject *parent = nullptr) : InspectorSection(parent) {}

    void setAccessible(const AtspiHandle &h) override
    {
        m_acc = h;
        setAvailable(m_acc.isValid() && atspi_accessible_is_hypertext(m_acc.get()));
        emit hypertextChanged();
    }

    QVariantList links() const;

signals:
    void hypertextChanged();
};

} // namespace a11y
