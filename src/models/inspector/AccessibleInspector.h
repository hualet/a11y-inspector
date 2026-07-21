// AccessibleInspector: the base Accessible interface — identity fields,
// states, attributes, relations. Always "available" for a valid accessible.
#pragma once

#include "InspectorSection.h"

#include <QString>
#include <QStringList>
#include <QVariantList>

namespace a11y {

class AccessibleInspector : public InspectorSection
{
    Q_OBJECT
    Q_PROPERTY(QString name READ name NOTIFY accessibleChanged)
    Q_PROPERTY(QString description READ description NOTIFY accessibleChanged)
    Q_PROPERTY(QString roleName READ roleName NOTIFY accessibleChanged)
    Q_PROPERTY(QString localizedRoleName READ localizedRoleName NOTIFY accessibleChanged)
    Q_PROPERTY(QStringList states READ states NOTIFY accessibleChanged)
    Q_PROPERTY(QStringList attributes READ attributes NOTIFY accessibleChanged)
    Q_PROPERTY(QVariantList relations READ relations NOTIFY accessibleChanged)
    Q_PROPERTY(QString helpText READ helpText NOTIFY accessibleChanged)
    Q_PROPERTY(QString locale READ locale NOTIFY accessibleChanged)
    Q_PROPERTY(QString accessibleId READ accessibleId NOTIFY accessibleChanged)
    Q_PROPERTY(qint32 processId READ processId NOTIFY accessibleChanged)

public:
    explicit AccessibleInspector(QObject *parent = nullptr) : InspectorSection(parent) {}

    void setAccessible(const AtspiHandle &h) override;
    void handleEvent(const A11yEvent &e) override;

    QString name() const { return m_acc.name(); }
    QString description() const { return m_acc.description(); }
    QString roleName() const { return m_acc.roleName(); }
    QString localizedRoleName() const { return m_acc.localizedRoleName(); }
    QStringList states() const;
    QStringList attributes() const;
    QVariantList relations() const;
    QString helpText() const;
    QString locale() const;
    QString accessibleId() const;
    qint32 processId() const { return m_acc.processId(); }

signals:
    void accessibleChanged();
};

} // namespace a11y
