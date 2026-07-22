#include "EditableTextInspector.h"

#include "AtspiUtils.h"

namespace a11y {

bool EditableTextInspector::insertText(int position, const QString &text)
{
    if (!available())
        return false;
    AtspiEditableText *et = atspi_accessible_get_editable_text_iface(m_acc.get());
    if (!et)
        return false;
    QByteArray utf8 = text.toUtf8();
    // AT-SPI InsertText's length is in characters, not bytes.
    bool ok = atspiCall([&](GError **e) {
        return atspi_editable_text_insert_text(et, position, utf8.constData(), text.length(), e);
    });
    g_object_unref(et);
    return ok;
}

bool EditableTextInspector::deleteText(int start, int end)
{
    if (!available())
        return false;
    AtspiEditableText *et = atspi_accessible_get_editable_text_iface(m_acc.get());
    if (!et)
        return false;
    bool ok = atspiCall([&](GError **e) {
        return atspi_editable_text_delete_text(et, start, end, e);
    });
    g_object_unref(et);
    return ok;
}

bool EditableTextInspector::setText(const QString &text)
{
    if (!available())
        return false;
    AtspiEditableText *et = atspi_accessible_get_editable_text_iface(m_acc.get());
    if (!et)
        return false;
    QByteArray utf8 = text.toUtf8();
    bool ok = atspiCall([&](GError **e) {
        return atspi_editable_text_set_text_contents(et, utf8.constData(), e);
    });
    g_object_unref(et);
    return ok;
}

} // namespace a11y
