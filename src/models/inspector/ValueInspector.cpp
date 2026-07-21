#include "ValueInspector.h"

#include "AtspiUtils.h"
#include "AtspiCore/AtspiEventListener.h"

namespace a11y {

void ValueInspector::handleEvent(const A11yEvent &e)
{
    if (!forMe(e.source))
        return;
    if (e.type == QStringLiteral("object:value-changed") ||
        (e.type == QStringLiteral("object:property-change") &&
         e.detail == QStringLiteral("accessible-value")))
        resync();
}

void ValueInspector::resync()
{
    m_currentValue = 0;
    if (available()) {
        AtspiValue *v = atspi_accessible_get_value_iface(m_acc.get());
        if (v) {
            gdouble cur = 0;
            atspiCall([&](GError **e) { cur = atspi_value_get_current_value(v, e); return true; });
            m_currentValue = cur;
            g_object_unref(v);
        }
    }
    emit valueChanged();
}

double ValueInspector::minimumValue() const
{
    if (!available())
        return 0;
    AtspiValue *v = atspi_accessible_get_value_iface(m_acc.get());
    if (!v)
        return 0;
    gdouble m = 0;
    atspiCall([&](GError **e) { m = atspi_value_get_minimum_value(v, e); return true; });
    g_object_unref(v);
    return m;
}

double ValueInspector::maximumValue() const
{
    if (!available())
        return 0;
    AtspiValue *v = atspi_accessible_get_value_iface(m_acc.get());
    if (!v)
        return 0;
    gdouble m = 0;
    atspiCall([&](GError **e) { m = atspi_value_get_maximum_value(v, e); return true; });
    g_object_unref(v);
    return m;
}

double ValueInspector::minimumIncrement() const
{
    if (!available())
        return 0;
    AtspiValue *v = atspi_accessible_get_value_iface(m_acc.get());
    if (!v)
        return 0;
    gdouble m = 0;
    atspiCall([&](GError **e) { m = atspi_value_get_minimum_increment(v, e); return true; });
    g_object_unref(v);
    return m;
}

bool ValueInspector::setValue(double v)
{
    if (!available())
        return false;
    AtspiValue *val = atspi_accessible_get_value_iface(m_acc.get());
    if (!val)
        return false;
    bool ok = atspiCall([&](GError **e) { return atspi_value_set_current_value(val, v, e); });
    g_object_unref(val);
    if (ok) {
        m_currentValue = v;
        emit valueChanged();
    }
    return ok;
}

} // namespace a11y
