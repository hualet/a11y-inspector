// InspectorSection: base for the per-interface inspector sub-objects owned by
// InterfaceInspector. Holds the current accessible, tracks whether the
// interface is present on it, and receives AT-SPI events routed from the root.
#pragma once

#include <QObject>

#include "AtspiCore/AtspiHandle.h"

namespace a11y {

struct A11yEvent;

class InspectorSection : public QObject
{
    Q_OBJECT
    // Whether the current accessible implements this interface.
    Q_PROPERTY(bool available READ available NOTIFY availableChanged)

public:
    explicit InspectorSection(QObject *parent = nullptr) : QObject(parent) {}
    ~InspectorSection() override = default;

    // Called by the root inspector on selection change. Recomputes
    // availability and re-caches interface data.
    virtual void setAccessible(const AtspiHandle &h) = 0;

    // Called by the root inspector for every AT-SPI event. Default: ignore.
    virtual void handleEvent(const A11yEvent &) {}

    bool available() const { return m_available; }

signals:
    void availableChanged();

protected:
    // True when the event source is the currently inspected accessible.
    bool forMe(const AtspiHandle &source) const { return source.get() == m_acc.get(); }

    void setAvailable(bool v)
    {
        if (m_available == v)
            return;
        m_available = v;
        emit availableChanged();
    }

    AtspiHandle m_acc;
    bool m_available = false;
};

} // namespace a11y
