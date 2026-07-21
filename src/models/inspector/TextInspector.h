// TextInspector: text content, character count and caret offset. Caret and
// content are cached and kept live via text-caret-moved / text-changed.
#pragma once

#include "InspectorSection.h"

#include <QString>
#include <QRectF>
#include <QVariantMap>

namespace a11y {

class TextInspector : public InspectorSection
{
    Q_OBJECT
    Q_PROPERTY(QString text READ text NOTIFY textChanged)
    Q_PROPERTY(int characterCount READ characterCount NOTIFY textChanged)
    Q_PROPERTY(int caretOffset READ caretOffset NOTIFY caretChanged)

public:
    explicit TextInspector(QObject *parent = nullptr) : InspectorSection(parent) {}

    void setAccessible(const AtspiHandle &h) override
    {
        m_acc = h;
        setAvailable(m_acc.isValid() && atspi_accessible_is_text(m_acc.get()));
        resyncText();
        resyncCaret();
    }

    void handleEvent(const A11yEvent &e) override;

    QString text() const { return m_text; }
    int characterCount() const { return m_characterCount; }
    int caretOffset() const { return m_caretOffset; }

    // Text attributes at offset: {start, end, attributes: ["k:v", ...]}.
    Q_INVOKABLE QVariantMap attributesAt(int offset) const;
    // Screen-coords bounding box of a text range (for Highlighter).
    Q_INVOKABLE QRectF rangeExtents(int start, int end) const;

signals:
    void textChanged();
    void caretChanged();

private:
    void resyncText();
    void resyncCaret();

    QString m_text;
    int m_characterCount = 0;
    int m_caretOffset = -1;
};

} // namespace a11y
