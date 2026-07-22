// EditableTextInspector: write access to editable text content —
// insert/delete/replace. The TextInspector's live text-changed path picks up
// the results, so no local echo suppression is needed (content view is
// read-only).
#pragma once

#include "InspectorSection.h"

#include <QString>

namespace a11y {

class EditableTextInspector : public InspectorSection
{
    Q_OBJECT

public:
    explicit EditableTextInspector(QObject *parent = nullptr) : InspectorSection(parent) {}

    void setAccessible(const AtspiHandle &h) override
    {
        m_acc = h;
        setAvailable(m_acc.isValid() && atspi_accessible_is_editable_text(m_acc.get()));
    }

    Q_INVOKABLE bool insertText(int position, const QString &text);
    Q_INVOKABLE bool deleteText(int start, int end);
    Q_INVOKABLE bool setText(const QString &text);
};

} // namespace a11y
