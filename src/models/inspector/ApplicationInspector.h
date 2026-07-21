// ApplicationInspector: toolkit/AT-SPI version info of application nodes.
#pragma once

#include "InspectorSection.h"

#include <QString>

namespace a11y {

class ApplicationInspector : public InspectorSection
{
    Q_OBJECT
    Q_PROPERTY(QString toolkitName READ toolkitName NOTIFY applicationChanged)
    Q_PROPERTY(QString toolkitVersion READ toolkitVersion NOTIFY applicationChanged)
    Q_PROPERTY(QString atspiVersion READ atspiVersion NOTIFY applicationChanged)
    Q_PROPERTY(qint32 appId READ appId NOTIFY applicationChanged)

public:
    explicit ApplicationInspector(QObject *parent = nullptr) : InspectorSection(parent) {}

    void setAccessible(const AtspiHandle &h) override
    {
        m_acc = h;
        setAvailable(m_acc.isValid() && m_acc.isApplication());
        emit applicationChanged();
    }

    QString toolkitName() const;
    QString toolkitVersion() const;
    QString atspiVersion() const;
    qint32 appId() const;

signals:
    void applicationChanged();
};

} // namespace a11y
