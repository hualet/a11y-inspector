#include "ApplicationInspector.h"

#include "AtspiUtils.h"

namespace a11y {

QString ApplicationInspector::toolkitName() const
{
    if (!available())
        return {};
    gchar *s = nullptr;
    atspiCall([&](GError **e) { s = atspi_accessible_get_toolkit_name(m_acc.get(), e); return true; });
    return takeGChar(s);
}

QString ApplicationInspector::toolkitVersion() const
{
    if (!available())
        return {};
    gchar *s = nullptr;
    atspiCall([&](GError **e) { s = atspi_accessible_get_toolkit_version(m_acc.get(), e); return true; });
    return takeGChar(s);
}

QString ApplicationInspector::atspiVersion() const
{
    if (!available())
        return {};
    gchar *s = nullptr;
    atspiCall([&](GError **e) { s = atspi_accessible_get_atspi_version(m_acc.get(), e); return true; });
    return takeGChar(s);
}

qint32 ApplicationInspector::appId() const
{
    if (!available())
        return -1;
    gint id = -1;
    atspiCall([&](GError **e) { id = atspi_accessible_get_id(m_acc.get(), e); return true; });
    return id;
}

} // namespace a11y
