// InterfaceInspector: exposes the currently-selected accessible's per-interface
// data to QML via Q_PROPERTY. Selection changes call setAccessible(); the
// inspector re-queries interfaces and emits change signals. Mutating actions
// (invokeAction, setValue, selection ops) are Q_INVOKABLE.
#pragma once

#include <QObject>
#include <QVariantList>
#include <QRectF>
#include <QPointer>
#include <QModelIndex>

#include "AtspiCore/AtspiHandle.h"

class QAbstractItemModel;

namespace a11y {

class AtspiBridge;

class InterfaceInspector : public QObject
{
    Q_OBJECT
    Q_PROPERTY(a11y::AtspiBridge *bridge READ bridge WRITE setBridge NOTIFY bridgeChanged)
    // Whether a valid accessible is currently selected.
    Q_PROPERTY(bool hasAccessible READ hasAccessible NOTIFY accessibleChanged)
    // Basic Accessible interface fields.
    Q_PROPERTY(QString name READ name NOTIFY accessibleChanged)
    Q_PROPERTY(QString description READ description NOTIFY accessibleChanged)
    Q_PROPERTY(QString roleName READ roleName NOTIFY accessibleChanged)
    Q_PROPERTY(QString localizedRoleName READ localizedRoleName NOTIFY accessibleChanged)
    Q_PROPERTY(QStringList states READ states NOTIFY accessibleChanged)
    Q_PROPERTY(QStringList attributes READ attributes NOTIFY accessibleChanged)
    Q_PROPERTY(QVariantList relations READ relations NOTIFY accessibleChanged)
    Q_PROPERTY(QString helpText READ helpText NOTIFY accessibleChanged)
    Q_PROPERTY(QString locale READ locale NOTIFY accessibleChanged)
    Q_PROPERTY(QString accessibleId READ accessibleId NOTIFY accessibleChanged)
    Q_PROPERTY(qint32 processId READ processId NOTIFY accessibleChanged)

    // Interface availability flags.
    Q_PROPERTY(bool hasAction READ hasAction NOTIFY accessibleChanged)
    Q_PROPERTY(bool hasComponent READ hasComponent NOTIFY accessibleChanged)
    Q_PROPERTY(bool hasText READ hasText NOTIFY accessibleChanged)
    Q_PROPERTY(bool hasValue READ hasValue NOTIFY accessibleChanged)
    Q_PROPERTY(bool hasSelection READ hasSelection NOTIFY accessibleChanged)
    Q_PROPERTY(bool isApplication READ isApplication NOTIFY accessibleChanged)

    // Action interface data: list of {name, description, keyBinding}.
    Q_PROPERTY(QVariantList actions READ actions NOTIFY accessibleChanged)
    // Component interface: {x,y,width,height,layer,layerName,alpha}.
    Q_PROPERTY(QRectF extents READ extents NOTIFY componentChanged)
    Q_PROPERTY(QString layerName READ layerName NOTIFY componentChanged)
    Q_PROPERTY(qreal alpha READ alpha NOTIFY componentChanged)
    // Text interface.
    Q_PROPERTY(QString text READ text NOTIFY accessibleChanged)
    Q_PROPERTY(int characterCount READ characterCount NOTIFY accessibleChanged)
    Q_PROPERTY(int caretOffset READ caretOffset NOTIFY accessibleChanged)
    // Value interface.
    Q_PROPERTY(double currentValue READ currentValue NOTIFY valueChanged)
    Q_PROPERTY(double minimumValue READ minimumValue NOTIFY accessibleChanged)
    Q_PROPERTY(double maximumValue READ maximumValue NOTIFY accessibleChanged)
    Q_PROPERTY(double minimumIncrement READ minimumIncrement NOTIFY accessibleChanged)
    // Application interface.
    Q_PROPERTY(QString toolkitName READ toolkitName NOTIFY accessibleChanged)
    Q_PROPERTY(QString toolkitVersion READ toolkitVersion NOTIFY accessibleChanged)
    Q_PROPERTY(QString atspiVersion READ atspiVersion NOTIFY accessibleChanged)
    Q_PROPERTY(qint32 appId READ appId NOTIFY accessibleChanged)
    // Selection interface.
    Q_PROPERTY(int selectedCount READ selectedCount NOTIFY selectionChanged)

public:
    explicit InterfaceInspector(QObject *parent = nullptr);
    ~InterfaceInspector() override;

    a11y::AtspiBridge *bridge() const { return m_bridge; }
    void setBridge(a11y::AtspiBridge *b);

    // Set the currently selected accessible (from QML via the tree model).
    Q_INVOKABLE void setAccessible(const a11y::AtspiHandle &h);
    Q_INVOKABLE void setAccessibleByIndex(QAbstractItemModel *model, const QModelIndex &index);

    bool hasAccessible() const { return m_acc.isValid(); }
    QString name() const;
    QString description() const;
    QString roleName() const;
    QString localizedRoleName() const;
    QStringList states() const;
    QStringList attributes() const;
    QVariantList relations() const;
    QString helpText() const;
    QString locale() const;
    QString accessibleId() const;
    qint32 processId() const;

    bool hasAction() const;
    bool hasComponent() const;
    bool hasText() const;
    bool hasValue() const;
    bool hasSelection() const;
    bool isApplication() const;

    QVariantList actions() const;
    QRectF extents() const;
    QString layerName() const;
    qreal alpha() const;
    QString text() const;
    int characterCount() const;
    int caretOffset() const;
    double currentValue() const;
    double minimumValue() const;
    double maximumValue() const;
    double minimumIncrement() const;
    QString toolkitName() const;
    QString toolkitVersion() const;
    QString atspiVersion() const;
    qint32 appId() const;
    int selectedCount() const;

    // Mutating operations.
    Q_INVOKABLE bool invokeAction(int index);
    Q_INVOKABLE bool setValue(double v);
    Q_INVOKABLE bool selectChild(int childIndex);
    Q_INVOKABLE bool deselectChild(int childIndex);
    Q_INVOKABLE bool selectAll();
    Q_INVOKABLE bool clearSelection();

    // Returns the extents rect (screen coords) for the current accessible;
    // used by Highlighter. Empty rect if not a component.
    Q_INVOKABLE QRectF screenExtents() const;

signals:
    void bridgeChanged();
    void accessibleChanged();
    void componentChanged();
    void valueChanged();
    void selectionChanged();

private:
    void resyncComponent();
    void resyncValue();
    void resyncSelection();
    void onEvent(const struct A11yEvent &e);

    AtspiBridge *m_bridge = nullptr;
    AtspiHandle m_acc;

    // Cached component/value/selection views refreshed on accessible change.
    QRectF m_extents;
    QString m_layerName;
    qreal m_alpha = 1.0;
    double m_currentValue = 0;
    int m_selectedCount = 0;
};

} // namespace a11y
