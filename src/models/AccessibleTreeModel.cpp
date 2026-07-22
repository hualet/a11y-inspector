#include "AccessibleTreeModel.h"
#include "AtspiCore/AtspiBridge.h"
#include "AtspiCore/AtspiEventListener.h"

#include <QDebug>
#include <QPointer>

namespace a11y {

struct AccessibleTreeModel::Node
{
    AtspiHandle handle;
    Node *parent = nullptr;
    QList<Node *> children;
    bool populated = false; // children list has been fetched at least once
    int childCount = 0;     // last known child count from atspi
    explicit Node(AtspiHandle h) : handle(std::move(h)) {}
    ~Node() { qDeleteAll(children); }
};

AccessibleTreeModel::AccessibleTreeModel(QObject *parent)
    : QAbstractItemModel(parent)
{
}

AccessibleTreeModel::~AccessibleTreeModel()
{
    delete m_root;
}

void AccessibleTreeModel::setBridge(AtspiBridge *b)
{
    if (m_bridge == b)
        return;
    m_bridge = b;
    rebuild();
    if (m_bridge)
        connect(m_bridge->eventListener(), &EventListener::event,
                this, &AccessibleTreeModel::onEvent);
    emit bridgeChanged();
}

void AccessibleTreeModel::rebuild()
{
    beginResetModel();
    delete m_root;
    m_root = nullptr;
    if (m_bridge) {
        m_root = new Node(m_bridge->desktop());
        if (m_root->handle.isValid()) {
            m_root->childCount = m_root->handle.childCount();
            // Eagerly populate the desktop's direct children (applications).
            m_root->populated = true;
            for (int i = 0; i < m_root->childCount; ++i) {
                AtspiHandle c = m_root->handle.childAt(i);
                if (c.isValid()) {
                    auto *n = new Node(c);
                    n->parent = m_root;
                    n->childCount = c.childCount();
                    m_root->children.append(n);
                }
            }
        }
    }
    endResetModel();
}

QHash<int, QByteArray> AccessibleTreeModel::roleNames() const
{
    return {
        {NameRole, "name"},
        {RoleNameRole, "roleName"},
        {ChildCountRole, "childCount"},
        {HasChildrenRole, "hasChildren"},
        {AccessibleRole, "accessibleRole"},
        {HandleRole, "handle"},
    };
}

int AccessibleTreeModel::columnCount(const QModelIndex &) const { return 1; }

AccessibleTreeModel::Node *AccessibleTreeModel::node(const QModelIndex &idx) const
{
    if (!idx.isValid())
        return m_root;
    return static_cast<Node *>(idx.internalPointer());
}

QModelIndex AccessibleTreeModel::index(int row, int column, const QModelIndex &parent) const
{
    if (column != 0)
        return {};
    Node *p = node(parent);
    if (!p || row < 0 || row >= p->children.size())
        return {};
    return createIndex(row, 0, p->children.at(row));
}

QModelIndex AccessibleTreeModel::parent(const QModelIndex &child) const
{
    if (!child.isValid())
        return {};
    Node *n = node(child);
    if (!n || !n->parent || n->parent == m_root)
        return {};
    Node *gp = n->parent->parent;
    if (!gp)
        return {};
    int row = gp->children.indexOf(n->parent);
    if (row < 0)
        return {};
    return createIndex(row, 0, n->parent);
}

int AccessibleTreeModel::rowCount(const QModelIndex &parent) const
{
    Node *n = node(parent);
    if (!n)
        return 0;
    if (!n->populated)
        return 0;
    return n->children.size();
}

bool AccessibleTreeModel::hasChildren(const QModelIndex &parent) const
{
    Node *n = node(parent);
    if (!n)
        return false;
    // Even if not populated, show expander if atspi reports children.
    refreshChildCount(n);
    return n->childCount > 0;
}

bool AccessibleTreeModel::canFetchMore(const QModelIndex &parent) const
{
    Node *n = node(parent);
    if (!n)
        return false;
    return !n->populated;
}

void AccessibleTreeModel::fetchMore(const QModelIndex &parent)
{
    Node *n = node(parent);
    if (!n || n->populated)
        return;
    refreshChildCount(n);
    if (n->childCount <= 0) {
        n->populated = true;
        return;
    }
    // Fetch all children synchronously; if perf matters for huge subtrees,
    // switch to QTimer::singleShot batching like accerciser's _popOnIdle.
    QList<Node *> fresh;
    fresh.reserve(n->childCount);
    for (int i = 0; i < n->childCount; ++i) {
        AtspiHandle c = n->handle.childAt(i);
        if (!c.isValid())
            continue;
        auto *cn = new Node(c);
        cn->parent = n;
        cn->childCount = c.childCount();
        fresh.append(cn);
    }
    if (!fresh.isEmpty()) {
        beginInsertRows(parent, 0, fresh.size() - 1);
        n->children = fresh;
        n->populated = true; // kept in sync via events from here on
        endInsertRows();
    } else {
        n->populated = true;
    }
}

void AccessibleTreeModel::refreshChildCount(Node *n) const
{
    if (!n || !n->handle.isValid())
        return;
    int c = n->handle.childCount();
    n->childCount = c;
}

QVariant AccessibleTreeModel::data(const QModelIndex &index, int role) const
{
    Node *n = node(index);
    if (!n || !n->handle.isValid())
        return {};
    switch (role) {
    case NameRole: {
        QString nm = n->handle.name();
        return nm.isEmpty() ? n->handle.roleName() : nm;
    }
    case RoleNameRole:
        return n->handle.roleName();
    case ChildCountRole:
        refreshChildCount(n);
        return n->childCount;
    case HasChildrenRole:
        refreshChildCount(n);
        return n->childCount > 0;
    case AccessibleRole:
        return int(n->handle.role());
    case HandleRole:
        return QVariant::fromValue(n->handle);
    }
    return {};
}

AtspiHandle AccessibleTreeModel::handleForIndex(const QModelIndex &idx) const
{
    Node *n = node(idx);
    return n ? n->handle : AtspiHandle();
}

AccessibleTreeModel::Node *AccessibleTreeModel::findNodeForHandle(const AtspiHandle &acc) const
{
    if (!acc.isValid())
        return nullptr;
    // Walk parents to build the path, then descend from root.
    QList<int> path;
    AtspiHandle cur = acc;
    while (cur.isValid()) {
        AtspiHandle p = cur.parent();
        if (!p.isValid())
            break; // reached desktop or orphan
        int idx = cur.indexInParent();
        if (idx < 0)
            return nullptr;
        path.prepend(idx);
        cur = p;
    }
    // cur is now the desktop (or top). Ensure we match root.
    if (!m_root || !m_root->handle.isValid())
        return nullptr;
    Node *n = m_root;
    for (int idx : path) {
        if (!n->populated)
            return nullptr;
        if (idx < 0 || idx >= n->children.size())
            return nullptr;
        n = n->children.at(idx);
    }
    return n;
}

QModelIndex AccessibleTreeModel::indexForNode(Node *n) const
{
    if (!n || n == m_root || !n->parent)
        return {};
    int row = n->parent->children.indexOf(n);
    if (row < 0)
        return {};
    return createIndex(row, 0, n);
}

QModelIndex AccessibleTreeModel::indexForHandle(const AtspiHandle &acc) const
{
    Node *n = findNodeForHandle(acc);
    return indexForNode(n);
}

QVariantList AccessibleTreeModel::indexChainForHandle(const AtspiHandle &acc)
{
    QVariantList chain;
    if (!acc.isValid() || !m_root)
        return chain;
    // Build the index path from atspi parents, then descend the model,
    // force-populating each node on the way.
    QList<int> path;
    AtspiHandle cur = acc;
    while (cur.isValid()) {
        AtspiHandle p = cur.parent();
        if (!p.isValid())
            break;
        int idx = cur.indexInParent();
        if (idx < 0)
            return {};
        path.prepend(idx);
        cur = p;
    }
    Node *n = m_root;
    for (int i : path) {
        if (!n->populated) {
            if (n == m_root)
                return {};
            fetchMore(indexForNode(n));
        }
        if (i < 0 || i >= n->children.size())
            return {};
        n = n->children.at(i);
        QModelIndex nidx = indexForNode(n);
        if (!nidx.isValid())
            return {};
        chain.append(nidx);
    }
    return chain;
}

void AccessibleTreeModel::refresh()
{
    rebuild();
}

void AccessibleTreeModel::refreshChildren(const QModelIndex &idx)
{
    Node *n = node(idx);
    if (!n || n == m_root) {
        rebuild();
        return;
    }
    if (!n->children.isEmpty()) {
        beginRemoveRows(idx, 0, n->children.size() - 1);
        qDeleteAll(n->children);
        n->children.clear();
        endRemoveRows();
    }
    n->populated = false;
    refreshChildCount(n);
}

void AccessibleTreeModel::onEvent(const A11yEvent &e)
{
    // Ignore events from our own process to avoid self-recursion.
    if (m_bridge && m_bridge->isSelfApp(e.source))
        return;

    if (e.type == QStringLiteral("object:children-changed"))
        handleChildrenChanged(e);
    else if (e.type == QStringLiteral("object:property-change"))
        handlePropertyChange(e);
}

void AccessibleTreeModel::handleChildrenChanged(const A11yEvent &e)
{
    Node *parent = findNodeForHandle(e.source);
    if (!parent)
        return;
    // detail1 = child index, detail2 sign: positive = add, negative = remove
    // (atspi convention: detail2 > 0 add, < 0 remove). Some sources put the
    // added/removed child in any_data as an AtspiAccessible (boxed).
    int idx = e.detail1;
    if (idx < 0)
        return;

    // Make sure parent is populated so we can mutate its children list.
    if (!parent->populated) {
        QModelIndex pidx = indexForNode(parent);
        if (pidx.isValid())
            fetchMore(pidx);
        else
            return;
    }

    refreshChildCount(parent);
    QModelIndex pidx = indexForNode(parent);

    bool added = e.detail2 >= 0;
    if (added) {
        if (idx > parent->children.size())
            idx = parent->children.size();
        AtspiHandle child = parent->handle.childAt(idx);
        if (!child.isValid())
            return;
        auto *cn = new Node(child);
        cn->parent = parent;
        cn->childCount = child.childCount();
        beginInsertRows(pidx, idx, idx);
        parent->children.insert(idx, cn);
        endInsertRows();
    } else {
        if (idx >= parent->children.size())
            return;
        beginRemoveRows(pidx, idx, idx);
        delete parent->children.takeAt(idx);
        endRemoveRows();
    }
}

void AccessibleTreeModel::handlePropertyChange(const A11yEvent &e)
{
    Node *n = findNodeForHandle(e.source);
    if (!n)
        return;
    QModelIndex idx = indexForNode(n);
    if (!idx.isValid())
        return;
    QVector<int> roles;
    if (e.detail == QStringLiteral("accessible-name"))
        roles << NameRole;
    else if (e.detail == QStringLiteral("accessible-role")) {
        roles << RoleNameRole << AccessibleRole << NameRole; // name may fall back to role
    } else if (e.detail == QStringLiteral("accessible-description")) {
        // not currently exposed; refresh name in case it was empty
        roles << NameRole;
    }
    if (!roles.isEmpty())
        emit dataChanged(idx, idx, roles);
}

} // namespace a11y
