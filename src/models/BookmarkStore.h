// BookmarkStore: persisted (application name, index path) bookmarks with
// jump-to-node resolution. Backed by QSettings as a JSON array.
#pragma once

#include <QAbstractListModel>
#include <QList>
#include <QVariant>

#include "AtspiCore/AtspiHandle.h"

namespace a11y {

class AtspiBridge;

class BookmarkStore : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Roles {
        LabelRole = Qt::UserRole + 1,
        AppNameRole,
        PathRole,
    };
    Q_ENUM(Roles)

    explicit BookmarkStore(AtspiBridge *bridge, QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    // Bookmark `h` as (its application's name, its index path within that
    // application). Paths relative to the app survive desktop child
    // reordering between sessions. No-op for our own app or detached nodes.
    Q_INVOKABLE void addForAccessible(const a11y::AtspiHandle &h);
    Q_INVOKABLE void removeAt(int row);
    // Resolve a bookmark back to a live accessible: find the application by
    // name among the desktop children, then descend the stored index path.
    // Invalid QVariant when the app is gone or the path no longer matches.
    Q_INVOKABLE QVariant resolve(int row);

private:
    struct Entry {
        QString label;
        QString appName;
        QString relPath; // dotted child indices relative to the application
    };

    void load();
    void save() const;

    AtspiBridge *m_bridge = nullptr;
    QList<Entry> m_entries;
};

} // namespace a11y
