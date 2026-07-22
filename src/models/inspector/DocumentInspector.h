// DocumentInspector: document locale and attributes.
#pragma once

#include "InspectorSection.h"

#include <QString>
#include <QStringList>

namespace a11y {

class DocumentInspector : public InspectorSection
{
    Q_OBJECT
    Q_PROPERTY(QString locale READ locale NOTIFY documentChanged)
    Q_PROPERTY(QStringList attributes READ attributes NOTIFY documentChanged)

public:
    explicit DocumentInspector(QObject *parent = nullptr) : InspectorSection(parent) {}

    void setAccessible(const AtspiHandle &h) override
    {
        m_acc = h;
        setAvailable(m_acc.isValid() && atspi_accessible_is_document(m_acc.get()));
        emit documentChanged();
    }

    QString locale() const;
    QStringList attributes() const;

signals:
    void documentChanged();
};

} // namespace a11y
