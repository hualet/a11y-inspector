// InterfaceInspector: root inspector exposed to QML as _inspector. Owns one
// sub-object per AT-SPI interface (accessible/application/component/action/
// text/value/selection) and routes selection changes and AT-SPI events to
// them. QML reads per-interface data via the CONSTANT sub-object properties.
#pragma once

#include <QObject>
#include <QRectF>
#include <QModelIndex>

#include "AtspiCore/AtspiHandle.h"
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

class QAbstractItemModel;

namespace a11y {

class AtspiBridge;
class InspectorSection;

class InterfaceInspector : public QObject
{
    Q_OBJECT
    Q_PROPERTY(a11y::AtspiBridge *bridge READ bridge WRITE setBridge NOTIFY bridgeChanged)
    // Whether a valid accessible is currently selected.
    Q_PROPERTY(bool hasAccessible READ hasAccessible NOTIFY accessibleChanged)
    // Dotted child-index path of the current accessible from the desktop.
    Q_PROPERTY(QString indexPath READ indexPath NOTIFY accessibleChanged)
    Q_PROPERTY(a11y::AccessibleInspector *accessible READ accessible CONSTANT)
    Q_PROPERTY(a11y::ApplicationInspector *application READ application CONSTANT)
    Q_PROPERTY(a11y::ComponentInspector *component READ component CONSTANT)
    Q_PROPERTY(a11y::ActionInspector *action READ action CONSTANT)
    Q_PROPERTY(a11y::TextInspector *text READ text CONSTANT)
    Q_PROPERTY(a11y::ValueInspector *value READ value CONSTANT)
    Q_PROPERTY(a11y::SelectionInspector *selection READ selection CONSTANT)
    Q_PROPERTY(a11y::DocumentInspector *document READ document CONSTANT)
    Q_PROPERTY(a11y::ImageInspector *image READ image CONSTANT)
    Q_PROPERTY(a11y::HypertextInspector *hypertext READ hypertext CONSTANT)
    Q_PROPERTY(a11y::TableInspector *table READ table CONSTANT)
    Q_PROPERTY(a11y::TableCellInspector *tableCell READ tableCell CONSTANT)
    Q_PROPERTY(a11y::EditableTextInspector *editableText READ editableText CONSTANT)

public:
    explicit InterfaceInspector(QObject *parent = nullptr);
    ~InterfaceInspector() override;

    a11y::AtspiBridge *bridge() const { return m_bridge; }
    void setBridge(AtspiBridge *b);

    // Set the currently selected accessible (from QML via the tree model).
    Q_INVOKABLE void setAccessible(const a11y::AtspiHandle &h);
    Q_INVOKABLE void setAccessibleByIndex(QAbstractItemModel *model, const QModelIndex &index);

    bool hasAccessible() const { return m_acc.isValid(); }
    QString indexPath() const { return m_acc.indexPath(); }

    AccessibleInspector *accessible() const { return m_accessible; }
    ApplicationInspector *application() const { return m_application; }
    ComponentInspector *component() const { return m_component; }
    ActionInspector *action() const { return m_action; }
    TextInspector *text() const { return m_text; }
    ValueInspector *value() const { return m_value; }
    SelectionInspector *selection() const { return m_selection; }
    DocumentInspector *document() const { return m_document; }
    ImageInspector *image() const { return m_image; }
    HypertextInspector *hypertext() const { return m_hypertext; }
    TableInspector *table() const { return m_table; }
    TableCellInspector *tableCell() const { return m_tableCell; }
    EditableTextInspector *editableText() const { return m_editableText; }

    // Screen-coords extents of the current accessible (for Highlighter).
    // Empty rect if not a component.
    Q_INVOKABLE QRectF screenExtents() const;

signals:
    void bridgeChanged();
    void accessibleChanged();

private:
    void onEvent(const struct A11yEvent &e);

    AtspiBridge *m_bridge = nullptr;
    AtspiHandle m_acc;

    AccessibleInspector *m_accessible = nullptr;
    ApplicationInspector *m_application = nullptr;
    ComponentInspector *m_component = nullptr;
    ActionInspector *m_action = nullptr;
    TextInspector *m_text = nullptr;
    ValueInspector *m_value = nullptr;
    SelectionInspector *m_selection = nullptr;
    DocumentInspector *m_document = nullptr;
    ImageInspector *m_image = nullptr;
    HypertextInspector *m_hypertext = nullptr;
    TableInspector *m_table = nullptr;
    TableCellInspector *m_tableCell = nullptr;
    EditableTextInspector *m_editableText = nullptr;
    QList<InspectorSection *> m_sections;
};

} // namespace a11y
