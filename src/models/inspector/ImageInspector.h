// ImageInspector: image description, locale and screen extents.
#pragma once

#include "InspectorSection.h"

#include <QRectF>
#include <QString>

namespace a11y {

class ImageInspector : public InspectorSection
{
    Q_OBJECT
    Q_PROPERTY(QString description READ description NOTIFY imageChanged)
    Q_PROPERTY(QString locale READ locale NOTIFY imageChanged)
    Q_PROPERTY(QRectF extents READ extents NOTIFY imageChanged)

public:
    explicit ImageInspector(QObject *parent = nullptr) : InspectorSection(parent) {}

    void setAccessible(const AtspiHandle &h) override
    {
        m_acc = h;
        setAvailable(m_acc.isValid() && atspi_accessible_is_image(m_acc.get()));
        resync();
    }

    QString description() const;
    QString locale() const;
    QRectF extents() const { return m_extents; }

signals:
    void imageChanged();

private:
    void resync();

    QRectF m_extents;
};

} // namespace a11y
