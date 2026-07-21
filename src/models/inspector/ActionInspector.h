// ActionInspector: list of named actions on the accessible; invokable.
#pragma once

#include "InspectorSection.h"

#include <QVariantList>

namespace a11y {

class ActionInspector : public InspectorSection
{
    Q_OBJECT
    Q_PROPERTY(QVariantList actions READ actions NOTIFY actionChanged)

public:
    explicit ActionInspector(QObject *parent = nullptr) : InspectorSection(parent) {}

    void setAccessible(const AtspiHandle &h) override
    {
        m_acc = h;
        setAvailable(m_acc.isValid() && atspi_accessible_is_action(m_acc.get()));
        emit actionChanged();
    }

    // List of {name, description, keyBinding}.
    QVariantList actions() const;

    Q_INVOKABLE bool invoke(int index);

signals:
    void actionChanged();
};

} // namespace a11y
