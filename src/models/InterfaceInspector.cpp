#include "InterfaceInspector.h"
#include "AtspiCore/AtspiBridge.h"
#include "AtspiCore/AtspiEventListener.h"
#include "AccessibleTreeModel.h"
#include "inspector/AccessibleInspector.h"
#include "inspector/ApplicationInspector.h"
#include "inspector/ComponentInspector.h"
#include "inspector/ActionInspector.h"
#include "inspector/TextInspector.h"
#include "inspector/ValueInspector.h"
#include "inspector/SelectionInspector.h"
#include "inspector/DocumentInspector.h"
#include "inspector/ImageInspector.h"
#include "inspector/HypertextInspector.h"
#include "inspector/TableInspector.h"
#include "inspector/TableCellInspector.h"
#include "inspector/EditableTextInspector.h"

namespace a11y {

InterfaceInspector::InterfaceInspector(QObject *parent)
    : QObject(parent)
    , m_accessible(new AccessibleInspector(this))
    , m_application(new ApplicationInspector(this))
    , m_component(new ComponentInspector(this))
    , m_action(new ActionInspector(this))
    , m_text(new TextInspector(this))
    , m_value(new ValueInspector(this))
    , m_selection(new SelectionInspector(this))
    , m_document(new DocumentInspector(this))
    , m_image(new ImageInspector(this))
    , m_hypertext(new HypertextInspector(this))
    , m_table(new TableInspector(this))
    , m_tableCell(new TableCellInspector(this))
    , m_editableText(new EditableTextInspector(this))
    , m_sections{m_accessible, m_application, m_component, m_action,
                 m_text, m_value, m_selection, m_document, m_image,
                 m_hypertext, m_table, m_tableCell, m_editableText}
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
    for (auto *s : m_sections)
        s->setAccessible(h);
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

QRectF InterfaceInspector::screenExtents() const
{
    return m_component->extents();
}

void InterfaceInspector::onEvent(const A11yEvent &e)
{
    if (m_bridge && m_bridge->isSelfApp(e.source))
        return;
    for (auto *s : m_sections)
        s->handleEvent(e);
}

} // namespace a11y
