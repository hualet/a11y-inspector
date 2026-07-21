// ValueInspector: range value with bounds; current value is writable and kept
// live via value-changed events.
#pragma once

#include "InspectorSection.h"

namespace a11y {

class ValueInspector : public InspectorSection
{
    Q_OBJECT
    Q_PROPERTY(double currentValue READ currentValue NOTIFY valueChanged)
    Q_PROPERTY(double minimumValue READ minimumValue NOTIFY valueChanged)
    Q_PROPERTY(double maximumValue READ maximumValue NOTIFY valueChanged)
    Q_PROPERTY(double minimumIncrement READ minimumIncrement NOTIFY valueChanged)

public:
    explicit ValueInspector(QObject *parent = nullptr) : InspectorSection(parent) {}

    void setAccessible(const AtspiHandle &h) override
    {
        m_acc = h;
        setAvailable(m_acc.isValid() && atspi_accessible_is_value(m_acc.get()));
        resync();
    }

    void handleEvent(const A11yEvent &e) override;

    double currentValue() const { return m_currentValue; }
    double minimumValue() const;
    double maximumValue() const;
    double minimumIncrement() const;

    Q_INVOKABLE bool setValue(double v);

signals:
    void valueChanged();

private:
    void resync();

    double m_currentValue = 0;
};

} // namespace a11y
