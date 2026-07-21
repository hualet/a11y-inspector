// Shared GLib/AT-SPI helpers for the inspector sections: GError-swallowing
// call wrapper, string ownership, and enum-to-name tables.
#pragma once

#include <QString>

#include <atspi/atspi.h>

namespace a11y {

// Run fn with a GError; free on error. Returns true on success.
template <typename F>
inline bool atspiCall(F &&f)
{
    GError *err = nullptr;
    bool ok = f(&err);
    if (err) {
        g_error_free(err);
        return false;
    }
    return ok;
}

inline QString takeGChar(gchar *s)
{
    if (!s)
        return {};
    QString q = QString::fromUtf8(s);
    g_free(s);
    return q;
}

// Common AT-SPI states -> human name. Unknown states fall back to "state#N".
inline QString stateName(AtspiStateType s)
{
    switch (s) {
    case ATSPI_STATE_INVALID: return QStringLiteral("invalid");
    case ATSPI_STATE_ACTIVE: return QStringLiteral("active");
    case ATSPI_STATE_ARMED: return QStringLiteral("armed");
    case ATSPI_STATE_BUSY: return QStringLiteral("busy");
    case ATSPI_STATE_CHECKED: return QStringLiteral("checked");
    case ATSPI_STATE_COLLAPSED: return QStringLiteral("collapsed");
    case ATSPI_STATE_DEFUNCT: return QStringLiteral("defunct");
    case ATSPI_STATE_EDITABLE: return QStringLiteral("editable");
    case ATSPI_STATE_ENABLED: return QStringLiteral("enabled");
    case ATSPI_STATE_EXPANDABLE: return QStringLiteral("expandable");
    case ATSPI_STATE_EXPANDED: return QStringLiteral("expanded");
    case ATSPI_STATE_FOCUSABLE: return QStringLiteral("focusable");
    case ATSPI_STATE_FOCUSED: return QStringLiteral("focused");
    case ATSPI_STATE_HAS_TOOLTIP: return QStringLiteral("has-tooltip");
    case ATSPI_STATE_HORIZONTAL: return QStringLiteral("horizontal");
    case ATSPI_STATE_ICONIFIED: return QStringLiteral("iconified");
    case ATSPI_STATE_MODAL: return QStringLiteral("modal");
    case ATSPI_STATE_MULTI_LINE: return QStringLiteral("multi-line");
    case ATSPI_STATE_MULTISELECTABLE: return QStringLiteral("multiselectable");
    case ATSPI_STATE_OPAQUE: return QStringLiteral("opaque");
    case ATSPI_STATE_PRESSED: return QStringLiteral("pressed");
    case ATSPI_STATE_RESIZABLE: return QStringLiteral("resizable");
    case ATSPI_STATE_SELECTABLE: return QStringLiteral("selectable");
    case ATSPI_STATE_SELECTED: return QStringLiteral("selected");
    case ATSPI_STATE_SENSITIVE: return QStringLiteral("sensitive");
    case ATSPI_STATE_SHOWING: return QStringLiteral("showing");
    case ATSPI_STATE_SINGLE_LINE: return QStringLiteral("single-line");
    case ATSPI_STATE_STALE: return QStringLiteral("stale");
    case ATSPI_STATE_TRANSIENT: return QStringLiteral("transient");
    case ATSPI_STATE_VERTICAL: return QStringLiteral("vertical");
    case ATSPI_STATE_VISIBLE: return QStringLiteral("visible");
    case ATSPI_STATE_MANAGES_DESCENDANTS: return QStringLiteral("manages-descendants");
    case ATSPI_STATE_INDETERMINATE: return QStringLiteral("indeterminate");
    case ATSPI_STATE_REQUIRED: return QStringLiteral("required");
    case ATSPI_STATE_TRUNCATED: return QStringLiteral("truncated");
    case ATSPI_STATE_ANIMATED: return QStringLiteral("animated");
    case ATSPI_STATE_INVALID_ENTRY: return QStringLiteral("invalid-entry");
    case ATSPI_STATE_SUPPORTS_AUTOCOMPLETION: return QStringLiteral("supports-autocompletion");
    case ATSPI_STATE_SELECTABLE_TEXT: return QStringLiteral("selectable-text");
    case ATSPI_STATE_IS_DEFAULT: return QStringLiteral("is-default");
    case ATSPI_STATE_VISITED: return QStringLiteral("visited");
    case ATSPI_STATE_CHECKABLE: return QStringLiteral("checkable");
    case ATSPI_STATE_HAS_POPUP: return QStringLiteral("has-popup");
    case ATSPI_STATE_READ_ONLY: return QStringLiteral("read-only");
    default: return QStringLiteral("state#%1").arg(int(s));
    }
}

inline QString relationName(AtspiRelationType r)
{
    switch (r) {
    case ATSPI_RELATION_NULL: return QStringLiteral("null");
    case ATSPI_RELATION_LABEL_FOR: return QStringLiteral("label-for");
    case ATSPI_RELATION_LABELLED_BY: return QStringLiteral("labelled-by");
    case ATSPI_RELATION_CONTROLLER_FOR: return QStringLiteral("controller-for");
    case ATSPI_RELATION_CONTROLLED_BY: return QStringLiteral("controlled-by");
    case ATSPI_RELATION_MEMBER_OF: return QStringLiteral("member-of");
    case ATSPI_RELATION_TOOLTIP_FOR: return QStringLiteral("tooltip-for");
    case ATSPI_RELATION_NODE_CHILD_OF: return QStringLiteral("node-child-of");
    case ATSPI_RELATION_NODE_PARENT_OF: return QStringLiteral("node-parent-of");
    case ATSPI_RELATION_EXTENDED: return QStringLiteral("extended");
    case ATSPI_RELATION_FLOWS_TO: return QStringLiteral("flows-to");
    case ATSPI_RELATION_FLOWS_FROM: return QStringLiteral("flows-from");
    case ATSPI_RELATION_SUBWINDOW_OF: return QStringLiteral("subwindow-of");
    case ATSPI_RELATION_EMBEDS: return QStringLiteral("embeds");
    case ATSPI_RELATION_EMBEDDED_BY: return QStringLiteral("embedded-by");
    case ATSPI_RELATION_POPUP_FOR: return QStringLiteral("popup-for");
    case ATSPI_RELATION_PARENT_WINDOW_OF: return QStringLiteral("parent-window-of");
    case ATSPI_RELATION_DESCRIPTION_FOR: return QStringLiteral("description-for");
    case ATSPI_RELATION_DESCRIBED_BY: return QStringLiteral("described-by");
    case ATSPI_RELATION_DETAILS: return QStringLiteral("details");
    case ATSPI_RELATION_DETAILS_FOR: return QStringLiteral("details-for");
    case ATSPI_RELATION_ERROR_MESSAGE: return QStringLiteral("error-message");
    case ATSPI_RELATION_ERROR_FOR: return QStringLiteral("error-for");
    default: return QStringLiteral("relation#%1").arg(int(r));
    }
}

inline QString componentLayerName(AtspiComponentLayer l)
{
    switch (l) {
    case ATSPI_LAYER_INVALID: return QStringLiteral("invalid");
    case ATSPI_LAYER_BACKGROUND: return QStringLiteral("background");
    case ATSPI_LAYER_CANVAS: return QStringLiteral("canvas");
    case ATSPI_LAYER_WIDGET: return QStringLiteral("widget");
    case ATSPI_LAYER_MDI: return QStringLiteral("mdi");
    case ATSPI_LAYER_POPUP: return QStringLiteral("popup");
    case ATSPI_LAYER_OVERLAY: return QStringLiteral("overlay");
    case ATSPI_LAYER_WINDOW: return QStringLiteral("window");
    default: return QStringLiteral("layer#%1").arg(int(l));
    }
}

} // namespace a11y
