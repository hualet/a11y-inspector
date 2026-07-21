// RAII handle over an AtspiAccessible (a GObject). Refs on copy, unrefs on destroy.
#pragma once

#include <atspi/atspi.h>

#include <QExplicitlySharedDataPointer>
#include <QString>
#include <QMetaType>

namespace a11y {

// Owning ref-counted wrapper around AtspiAccessible.
// Behaves like a smart pointer: null by default; copy shares the same GObject
// and bumps the refcount. The wrapped pointer is never null when isValid().
class AtspiHandle
{
public:
    AtspiHandle() = default;
    explicit AtspiHandle(AtspiAccessible *acc, bool addRef = true)
        : m_acc(acc)
    {
        if (m_acc && addRef)
            g_object_ref(m_acc);
    }

    AtspiHandle(const AtspiHandle &o) : m_acc(o.m_acc)
    {
        if (m_acc)
            g_object_ref(m_acc);
    }
    AtspiHandle &operator=(const AtspiHandle &o)
    {
        if (this != &o) {
            if (o.m_acc)
                g_object_ref(o.m_acc);
            if (m_acc)
                g_object_unref(m_acc);
            m_acc = o.m_acc;
        }
        return *this;
    }
    AtspiHandle(AtspiHandle &&o) noexcept : m_acc(o.m_acc) { o.m_acc = nullptr; }
    AtspiHandle &operator=(AtspiHandle &&o) noexcept
    {
        if (this != &o) {
            if (m_acc)
                g_object_unref(m_acc);
            m_acc = o.m_acc;
            o.m_acc = nullptr;
        }
        return *this;
    }
    ~AtspiHandle()
    {
        if (m_acc)
            g_object_unref(m_acc);
    }

    bool isNull() const { return m_acc == nullptr; }
    bool isValid() const { return m_acc != nullptr; }
    AtspiAccessible *get() const { return m_acc; }
    AtspiAccessible *operator->() const { return m_acc; }
    explicit operator bool() const { return m_acc != nullptr; }

    // Convenience getters used across the app. All swallow GError and return
    // empty/default on failure so callers don't need to deal with GLib errors.
    QString name() const;
    QString description() const;
    QString roleName() const;
    QString localizedRoleName() const;
    AtspiRole role() const;
    gint childCount() const;
    AtspiHandle parent() const;
    gint indexInParent() const;
    AtspiHandle childAt(gint index) const;
    bool isApplication() const;

    // Process id of the owning application, or -1 if unknown.
    qint32 processId() const;

    // Stable identity for event-source matching: (application name, index path
    // from app root). Empty if the accessible is the desktop.
    QString indexPath() const;

private:
    AtspiAccessible *m_acc = nullptr;
};

} // namespace a11y

Q_DECLARE_METATYPE(a11y::AtspiHandle)
