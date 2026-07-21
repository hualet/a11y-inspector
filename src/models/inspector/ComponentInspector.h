// ComponentInspector: on-screen geometry — screen extents, layer, alpha.
// Extents are cached and resynced on bounds-changed events.
#pragma once

#include "InspectorSection.h"

#include <QRectF>
#include <QString>

namespace a11y {

class ComponentInspector : public InspectorSection
{
    Q_OBJECT
    Q_PROPERTY(QRectF extents READ extents NOTIFY componentChanged)
    Q_PROPERTY(QString layerName READ layerName NOTIFY componentChanged)
    Q_PROPERTY(qreal alpha READ alpha NOTIFY componentChanged)

public:
    explicit ComponentInspector(QObject *parent = nullptr) : InspectorSection(parent) {}

    void setAccessible(const AtspiHandle &h) override
    {
        m_acc = h;
        setAvailable(m_acc.isValid() && atspi_accessible_is_component(m_acc.get()));
        resync();
    }

    void handleEvent(const A11yEvent &e) override;

    QRectF extents() const { return m_extents; }
    QString layerName() const { return m_layerName; }
    qreal alpha() const { return m_alpha; }

signals:
    void componentChanged();

private:
    void resync();

    QRectF m_extents;
    QString m_layerName;
    qreal m_alpha = 1.0;
};

} // namespace a11y
