#include "TextInspector.h"

#include "AtspiUtils.h"
#include "AtspiCore/AtspiEventListener.h"

namespace a11y {

void TextInspector::handleEvent(const A11yEvent &e)
{
    if (!forMe(e.source))
        return;
    if (e.type == QStringLiteral("object:text-caret-moved"))
        resyncCaret();
    else if (e.type.startsWith(QStringLiteral("object:text-changed")))
        resyncText();
}

void TextInspector::resyncText()
{
    m_text.clear();
    m_characterCount = 0;
    if (available()) {
        AtspiText *t = atspi_accessible_get_text_iface(m_acc.get());
        if (t) {
            gint count = 0;
            atspiCall([&](GError **e) { count = atspi_text_get_character_count(t, e); return true; });
            gchar *s = nullptr;
            atspiCall([&](GError **e) { s = atspi_text_get_text(t, 0, count, e); return true; });
            m_characterCount = count;
            m_text = takeGChar(s);
            g_object_unref(t);
        }
    }
    emit textChanged();
}

void TextInspector::resyncCaret()
{
    m_caretOffset = -1;
    if (available()) {
        AtspiText *t = atspi_accessible_get_text_iface(m_acc.get());
        if (t) {
            gint n = -1;
            atspiCall([&](GError **e) { n = atspi_text_get_caret_offset(t, e); return true; });
            m_caretOffset = n;
            g_object_unref(t);
        }
    }
    emit caretChanged();
}

} // namespace a11y
