#include "InterfaceInspector.h"
#include "AtspiCore/AtspiBridge.h"
#include "AtspiCore/AtspiEventListener.h"
#include "AccessibleTreeModel.h"

#include <QModelIndex>
#include <QAbstractItemModel>
#include <QDebug>

#include <atspi/atspi.h>

namespace a11y {

namespace {

// Run fn with a GError; free on error. Returns true on success.
template <typename F>
bool call(F &&f)
{
    GError *err = nullptr;
    bool ok = f(&err);
    if (err) {
        g_error_free(err);
        return false;
    }
    return ok;
}

QString takeGChar(gchar *s)
{
    if (!s)
        return {};
    QString q = QString::fromUtf8(s);
    g_free(s);
    return q;
}

// Common AT-SPI states -> human name. Unknown states fall back to "state#N".
QString stateName(AtspiStateType s)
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

QString relationName(AtspiRelationType r)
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

QString componentLayerName(AtspiComponentLayer l)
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

} // namespace

InterfaceInspector::InterfaceInspector(QObject *parent)
    : QObject(parent)
{
    qRegisterMetaType<a11y::A11yEvent>("a11y::A11yEvent");
}

InterfaceInspector::~InterfaceInspector() = default;

void InterfaceInspector::setBridge(AtspiBridge *b)
{
    if (m_bridge == b)
        return;
    if (m_bridge)
        disconnect(m_bridge->eventListener(), &EventListener::event,
                   this, &InterfaceInspector::onEvent);
    m_bridge = b;
    if (m_bridge)
        connect(m_bridge->eventListener(), &EventListener::event,
                this, &InterfaceInspector::onEvent);
    emit bridgeChanged();
}

void InterfaceInspector::setAccessible(const AtspiHandle &h)
{
    if (h.get() == m_acc.get())
        return;
    m_acc = h;
    resyncComponent();
    resyncValue();
    resyncSelection();
    emit accessibleChanged();
}

void InterfaceInspector::setAccessibleByIndex(QAbstractItemModel *model, const QModelIndex &index)
{
    if (!model || !index.isValid()) {
        setAccessible({});
        return;
    }
    auto *tree = qobject_cast<AccessibleTreeModel *>(model);
    if (!tree) {
        setAccessible({});
        return;
    }
    setAccessible(tree->handleForIndex(index));
}

// ---- Accessible interface ----
QString InterfaceInspector::name() const { return m_acc.name(); }
QString InterfaceInspector::description() const { return m_acc.description(); }
QString InterfaceInspector::roleName() const { return m_acc.roleName(); }
QString InterfaceInspector::localizedRoleName() const { return m_acc.localizedRoleName(); }

QStringList InterfaceInspector::states() const
{
    if (!m_acc.isValid())
        return {};
    AtspiStateSet *set = atspi_accessible_get_state_set(m_acc.get());
    if (!set)
        return {};
    GArray *arr = atspi_state_set_get_states(set);
    QStringList out;
    if (arr) {
        for (guint i = 0; i < arr->len; ++i) {
            AtspiStateType s = g_array_index(arr, AtspiStateType, i);
            out << stateName(s);
        }
        g_array_free(arr, true);
    }
    g_object_unref(set);
    return out;
}

QStringList InterfaceInspector::attributes() const
{
    if (!m_acc.isValid())
        return {};
    GHashTable *ht = nullptr;
    call([&](GError **e) { ht = atspi_accessible_get_attributes(m_acc.get(), e); return true; });
    if (!ht)
        return {};
    QStringList out;
    GHashTableIter iter;
    gpointer k, v;
    g_hash_table_iter_init(&iter, ht);
    while (g_hash_table_iter_next(&iter, &k, &v))
        out << QStringLiteral("%1:%2").arg(QString::fromUtf8((const char *)k),
                                           QString::fromUtf8((const char *)v));
    g_hash_table_destroy(ht);
    return out;
}

QVariantList InterfaceInspector::relations() const
{
    if (!m_acc.isValid())
        return {};
    GArray *arr = nullptr;
    call([&](GError **e) { arr = atspi_accessible_get_relation_set(m_acc.get(), e); return true; });
    if (!arr)
        return {};
    QVariantList out;
    for (guint i = 0; i < arr->len; ++i) {
        AtspiRelation *r = g_array_index(arr, AtspiRelation *, i);
        if (!r)
            continue;
        AtspiRelationType rt = atspi_relation_get_relation_type(r);
        gint n = atspi_relation_get_n_targets(r);
        QStringList targets;
        for (gint j = 0; j < n; ++j) {
            AtspiAccessible *t = atspi_relation_get_target(r, j);
            if (t) {
                gchar *nm = nullptr;
                GError *e = nullptr;
                nm = atspi_accessible_get_name(t, &e);
                if (e) g_error_free(e);
                targets << (nm ? QString::fromUtf8(nm) : QStringLiteral("<unnamed>"));
                if (nm) g_free(nm);
                g_object_unref(t);
            }
        }
        out << QVariantMap{{"type", relationName(rt)}, {"targets", targets}};
        g_object_unref(r);
    }
    g_array_free(arr, true);
    return out;
}

QString InterfaceInspector::helpText() const
{
    if (!m_acc.isValid())
        return {};
    gchar *s = nullptr;
    call([&](GError **e) { s = atspi_accessible_get_help_text(m_acc.get(), e); return true; });
    return takeGChar(s);
}

QString InterfaceInspector::locale() const
{
    if (!m_acc.isValid())
        return {};
    const gchar *s = nullptr;
    call([&](GError **e) { s = atspi_accessible_get_object_locale(m_acc.get(), e); return s != nullptr; });
    return s ? QString::fromUtf8(s) : QString();
}

QString InterfaceInspector::accessibleId() const
{
    if (!m_acc.isValid())
        return {};
    gchar *s = nullptr;
    call([&](GError **e) { s = atspi_accessible_get_accessible_id(m_acc.get(), e); return true; });
    return takeGChar(s);
}

qint32 InterfaceInspector::processId() const { return m_acc.processId(); }

// ---- interface availability ----
bool InterfaceInspector::hasAction() const { return m_acc.isValid() && atspi_accessible_is_action(m_acc.get()); }
bool InterfaceInspector::hasComponent() const { return m_acc.isValid() && atspi_accessible_is_component(m_acc.get()); }
bool InterfaceInspector::hasText() const { return m_acc.isValid() && atspi_accessible_is_text(m_acc.get()); }
bool InterfaceInspector::hasValue() const { return m_acc.isValid() && atspi_accessible_is_value(m_acc.get()); }
bool InterfaceInspector::hasSelection() const { return m_acc.isValid() && atspi_accessible_is_selection(m_acc.get()); }
bool InterfaceInspector::isApplication() const { return m_acc.isApplication(); }

// ---- Action ----
QVariantList InterfaceInspector::actions() const
{
    if (!hasAction())
        return {};
    AtspiAction *a = atspi_accessible_get_action_iface(m_acc.get());
    if (!a)
        return {};
    gint n = 0;
    call([&](GError **e) { n = atspi_action_get_n_actions(a, e); return true; });
    QVariantList out;
    for (gint i = 0; i < n; ++i) {
        gchar *name = nullptr, *desc = nullptr, *kb = nullptr;
        call([&](GError **e) { name = atspi_action_get_action_name(a, i, e); return true; });
        call([&](GError **e) { desc = atspi_action_get_action_description(a, i, e); return true; });
        call([&](GError **e) { kb = atspi_action_get_key_binding(a, i, e); return true; });
        out << QVariantMap{{"name", takeGChar(name)},
                          {"description", takeGChar(desc)},
                          {"keyBinding", takeGChar(kb)}};
    }
    g_object_unref(a);
    return out;
}

bool InterfaceInspector::invokeAction(int index)
{
    if (!hasAction())
        return false;
    AtspiAction *a = atspi_accessible_get_action_iface(m_acc.get());
    if (!a)
        return false;
    bool ok = call([&](GError **e) { return atspi_action_do_action(a, index, e); });
    g_object_unref(a);
    return ok;
}

// ---- Component ----
void InterfaceInspector::resyncComponent()
{
    m_extents = {};
    m_layerName.clear();
    m_alpha = 1.0;
    if (!hasComponent())
        return;
    AtspiComponent *c = atspi_accessible_get_component_iface(m_acc.get());
    if (!c)
        return;
    AtspiRect *r = nullptr;
    call([&](GError **e) { r = atspi_component_get_extents(c, ATSPI_COORD_TYPE_SCREEN, e); return true; });
    if (r) {
        m_extents = QRectF(r->x, r->y, r->width, r->height);
        g_boxed_free(ATSPI_TYPE_RECT, r);
    }
    AtspiComponentLayer layer = ATSPI_LAYER_INVALID;
    call([&](GError **e) { layer = atspi_component_get_layer(c, e); return true; });
    m_layerName = componentLayerName(layer);
    gdouble al = 1.0;
    call([&](GError **e) { al = atspi_component_get_alpha(c, e); return true; });
    m_alpha = al;
    g_object_unref(c);
    emit componentChanged();
}

QRectF InterfaceInspector::extents() const { return m_extents; }
QString InterfaceInspector::layerName() const { return m_layerName; }
qreal InterfaceInspector::alpha() const { return m_alpha; }

QRectF InterfaceInspector::screenExtents() const { return m_extents; }

// ---- Text ----
QString InterfaceInspector::text() const
{
    if (!hasText())
        return {};
    AtspiText *t = atspi_accessible_get_text_iface(m_acc.get());
    if (!t)
        return {};
    gint count = 0;
    call([&](GError **e) { count = atspi_text_get_character_count(t, e); return true; });
    gchar *s = nullptr;
    call([&](GError **e) { s = atspi_text_get_text(t, 0, count, e); return true; });
    g_object_unref(t);
    return takeGChar(s);
}

int InterfaceInspector::characterCount() const
{
    if (!hasText())
        return 0;
    AtspiText *t = atspi_accessible_get_text_iface(m_acc.get());
    if (!t)
        return 0;
    gint n = 0;
    call([&](GError **e) { n = atspi_text_get_character_count(t, e); return true; });
    g_object_unref(t);
    return n;
}

int InterfaceInspector::caretOffset() const
{
    if (!hasText())
        return -1;
    AtspiText *t = atspi_accessible_get_text_iface(m_acc.get());
    if (!t)
        return -1;
    gint n = -1;
    call([&](GError **e) { n = atspi_text_get_caret_offset(t, e); return true; });
    g_object_unref(t);
    return n;
}

// ---- Value ----
void InterfaceInspector::resyncValue()
{
    m_currentValue = 0;
    if (!hasValue())
        return;
    AtspiValue *v = atspi_accessible_get_value_iface(m_acc.get());
    if (!v)
        return;
    gdouble cur = 0;
    call([&](GError **e) { cur = atspi_value_get_current_value(v, e); return true; });
    m_currentValue = cur;
    g_object_unref(v);
    emit valueChanged();
}

double InterfaceInspector::currentValue() const { return m_currentValue; }
double InterfaceInspector::minimumValue() const
{
    if (!hasValue())
        return 0;
    AtspiValue *v = atspi_accessible_get_value_iface(m_acc.get());
    if (!v)
        return 0;
    gdouble m = 0;
    call([&](GError **e) { m = atspi_value_get_minimum_value(v, e); return true; });
    g_object_unref(v);
    return m;
}
double InterfaceInspector::maximumValue() const
{
    if (!hasValue())
        return 0;
    AtspiValue *v = atspi_accessible_get_value_iface(m_acc.get());
    if (!v)
        return 0;
    gdouble m = 0;
    call([&](GError **e) { m = atspi_value_get_maximum_value(v, e); return true; });
    g_object_unref(v);
    return m;
}
double InterfaceInspector::minimumIncrement() const
{
    if (!hasValue())
        return 0;
    AtspiValue *v = atspi_accessible_get_value_iface(m_acc.get());
    if (!v)
        return 0;
    gdouble m = 0;
    call([&](GError **e) { m = atspi_value_get_minimum_increment(v, e); return true; });
    g_object_unref(v);
    return m;
}

bool InterfaceInspector::setValue(double v)
{
    if (!hasValue())
        return false;
    AtspiValue *val = atspi_accessible_get_value_iface(m_acc.get());
    if (!val)
        return false;
    bool ok = call([&](GError **e) { return atspi_value_set_current_value(val, v, e); });
    g_object_unref(val);
    if (ok) {
        m_currentValue = v;
        emit valueChanged();
    }
    return ok;
}

// ---- Application ----
QString InterfaceInspector::toolkitName() const
{
    if (!m_acc.isValid())
        return {};
    gchar *s = nullptr;
    call([&](GError **e) { s = atspi_accessible_get_toolkit_name(m_acc.get(), e); return true; });
    return takeGChar(s);
}
QString InterfaceInspector::toolkitVersion() const
{
    if (!m_acc.isValid())
        return {};
    gchar *s = nullptr;
    call([&](GError **e) { s = atspi_accessible_get_toolkit_version(m_acc.get(), e); return true; });
    return takeGChar(s);
}
QString InterfaceInspector::atspiVersion() const
{
    if (!m_acc.isValid())
        return {};
    gchar *s = nullptr;
    call([&](GError **e) { s = atspi_accessible_get_atspi_version(m_acc.get(), e); return true; });
    return takeGChar(s);
}
qint32 InterfaceInspector::appId() const
{
    if (!m_acc.isValid())
        return -1;
    gint id = -1;
    call([&](GError **e) { id = atspi_accessible_get_id(m_acc.get(), e); return true; });
    return id;
}

// ---- Selection ----
void InterfaceInspector::resyncSelection()
{
    m_selectedCount = 0;
    if (!hasSelection())
        return;
    AtspiSelection *s = atspi_accessible_get_selection_iface(m_acc.get());
    if (!s)
        return;
    gint n = 0;
    call([&](GError **e) { n = atspi_selection_get_n_selected_children(s, e); return true; });
    m_selectedCount = n;
    g_object_unref(s);
    emit selectionChanged();
}

int InterfaceInspector::selectedCount() const { return m_selectedCount; }

bool InterfaceInspector::selectChild(int childIndex)
{
    if (!hasSelection())
        return false;
    AtspiSelection *s = atspi_accessible_get_selection_iface(m_acc.get());
    bool ok = call([&](GError **e) { return atspi_selection_select_child(s, childIndex, e); });
    g_object_unref(s);
    resyncSelection();
    return ok;
}
bool InterfaceInspector::deselectChild(int childIndex)
{
    if (!hasSelection())
        return false;
    AtspiSelection *s = atspi_accessible_get_selection_iface(m_acc.get());
    bool ok = call([&](GError **e) { return atspi_selection_deselect_child(s, childIndex, e); });
    g_object_unref(s);
    resyncSelection();
    return ok;
}
bool InterfaceInspector::selectAll()
{
    if (!hasSelection())
        return false;
    AtspiSelection *s = atspi_accessible_get_selection_iface(m_acc.get());
    bool ok = call([&](GError **e) { return atspi_selection_select_all(s, e); });
    g_object_unref(s);
    resyncSelection();
    return ok;
}
bool InterfaceInspector::clearSelection()
{
    if (!hasSelection())
        return false;
    AtspiSelection *s = atspi_accessible_get_selection_iface(m_acc.get());
    bool ok = call([&](GError **e) { return atspi_selection_clear_selection(s, e); });
    g_object_unref(s);
    resyncSelection();
    return ok;
}

void InterfaceInspector::onEvent(const A11yEvent &e)
{
    if (m_bridge && m_bridge->isSelfApp(e.source))
        return;
    // Only react to events for the currently selected accessible.
    if (e.source.get() != m_acc.get())
        return;

    if (e.type == QStringLiteral("object:bounds-changed") ||
        e.type == QStringLiteral("object:visible-data-changed")) {
        resyncComponent();
    } else if (e.type == QStringLiteral("object:value-changed") ||
               e.detail == QStringLiteral("accessible-value")) {
        resyncValue();
    } else if (e.type == QStringLiteral("object:state-changed") &&
               e.detail == QStringLiteral("selected")) {
        resyncSelection();
    } else if (e.type == QStringLiteral("object:property-change") &&
               (e.detail == QStringLiteral("accessible-name") ||
                e.detail == QStringLiteral("accessible-description") ||
                e.detail == QStringLiteral("accessible-role"))) {
        emit accessibleChanged();
    }
}

} // namespace a11y
