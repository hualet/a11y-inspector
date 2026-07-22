// AccessibleTreeModel: a QAbstractItemModel exposing the AT-SPI desktop tree.
// Lazy: rows under a node are only fetched when the view asks (canFetchMore/
// fetchMore). Updated live from AT-SPI children-changed / property-change
// events via AtspiEventListener.
#pragma once

#include <QAbstractItemModel>
#include <QHash>
#include <QList>

#include "AtspiCore/AtspiHandle.h"

namespace a11y {

class AtspiBridge;

class AccessibleTreeModel : public QAbstractItemModel
{
    Q_OBJECT
    Q_PROPERTY(a11y::AtspiBridge *bridge READ bridge WRITE setBridge NOTIFY bridgeChanged)

public:
    enum Roles {
        NameRole = Qt::DisplayRole,        // display text = name
        RoleNameRole = Qt::UserRole + 1,   // role display name
        ChildCountRole,                    // number of children (live)
        HasChildrenRole,                   // whether children exist (for lazy expander)
        AccessibleRole,                    // raw AtspiRole (for icon mapping in QML)
        HandleRole,                        // internal: opaque accessible handle pointer
    };
    Q_ENUM(Roles)

    explicit AccessibleTreeModel(QObject *parent = nullptr);
    ~AccessibleTreeModel() override;

    a11y::AtspiBridge *bridge() const { return m_bridge; }
    void setBridge(a11y::AtspiBridge *b);

    // QAbstractItemModel
    QModelIndex index(int row, int column, const QModelIndex &parent) const override;
    QModelIndex parent(const QModelIndex &child) const override;
    int rowCount(const QModelIndex &parent) const override;
    int columnCount(const QModelIndex &parent) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;
    bool canFetchMore(const QModelIndex &parent) const override;
    void fetchMore(const QModelIndex &parent) override;
    bool hasChildren(const QModelIndex &parent) const override;

    // Resolve a QModelIndex to its AtspiHandle. Invalid index returns null.
    AtspiHandle handleForIndex(const QModelIndex &idx) const;
    // Find the model index for a given accessible by walking parents. Returns
    // invalid if not yet populated; the caller can fetchMore along the path.
    QModelIndex indexForHandle(const AtspiHandle &acc) const;

    // Jump/reveal support: populate along the handle's path and return the
    // QModelIndex chain (root-first, including the target). Empty on failure.
    Q_INVOKABLE QVariantList indexChainForHandle(const AtspiHandle &acc);
    // Rebuild the whole tree from the desktop.
    Q_INVOKABLE void refresh();
    // Drop a node's fetched children so the view re-fetches on next expand.
    Q_INVOKABLE void refreshChildren(const QModelIndex &idx);

signals:
    void bridgeChanged();

private:
    struct Node;
    Node *node(const QModelIndex &idx) const;
    QModelIndex indexForNode(Node *n) const;
    void refreshChildCount(Node *n) const;
    void rebuild();

    // Build path -> node lookup by walking parents from a handle.
    Node *findNodeForHandle(const AtspiHandle &acc) const;

    // Event handlers (connected in setBridge).
    void onEvent(const struct A11yEvent &e);
    void handleChildrenChanged(const struct A11yEvent &e);
    void handlePropertyChange(const struct A11yEvent &e);

    AtspiBridge *m_bridge = nullptr;
    Node *m_root = nullptr; // desktop root, owned.
};

} // namespace a11y
