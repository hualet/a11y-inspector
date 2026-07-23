#include "BookmarkStore.h"

#include "AtspiCore/AtspiBridge.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSettings>

namespace a11y {

namespace {
const QString kSettingsKey = QStringLiteral("bookmarks");
}

BookmarkStore::BookmarkStore(AtspiBridge *bridge, QObject *parent)
    : QAbstractListModel(parent)
    , m_bridge(bridge)
{
    load();
}

int BookmarkStore::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_entries.size();
}

QHash<int, QByteArray> BookmarkStore::roleNames() const
{
    return {
        {LabelRole, "label"},
        {AppNameRole, "appName"},
        {PathRole, "path"},
    };
}

QVariant BookmarkStore::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.size())
        return {};
    const Entry &en = m_entries.at(index.row());
    switch (role) {
    case LabelRole:
        return en.label;
    case AppNameRole:
        return en.appName;
    case PathRole:
        return en.relPath;
    }
    return {};
}

void BookmarkStore::addForAccessible(const AtspiHandle &h)
{
    if (!h.isValid() || !m_bridge)
        return;
    // Walk up to the application ancestor, collecting the child indices
    // below it (the application's own desktop index is deliberately left out).
    QList<int> indices;
    AtspiHandle app;
    AtspiHandle cur = h;
    while (cur.isValid()) {
        if (cur.isApplication()) {
            app = cur;
            break;
        }
        AtspiHandle p = cur.parent();
        if (!p.isValid())
            return; // detached from the desktop tree
        indices.prepend(cur.indexInParent());
        cur = p;
    }
    if (!app.isValid() || m_bridge->isSelfApp(app))
        return;

    Entry en;
    en.appName = app.name();
    en.label = h.name().isEmpty() ? h.roleName() : h.name();
    if (en.label.isEmpty())
        en.label = en.appName;
    for (int i = 0; i < indices.size(); ++i) {
        if (i > 0)
            en.relPath += QLatin1Char('.');
        en.relPath += QString::number(indices.at(i));
    }

    beginInsertRows({}, m_entries.size(), m_entries.size());
    m_entries.append(en);
    endInsertRows();
    save();
}

void BookmarkStore::removeAt(int row)
{
    if (row < 0 || row >= m_entries.size())
        return;
    beginRemoveRows({}, row, row);
    m_entries.removeAt(row);
    endRemoveRows();
    save();
}

QVariant BookmarkStore::resolve(int row)
{
    if (row < 0 || row >= m_entries.size() || !m_bridge)
        return {};
    const Entry &en = m_entries.at(row);

    AtspiHandle app;
    AtspiHandle desktop = m_bridge->desktop();
    const gint n = desktop.childCount();
    for (gint i = 0; i < n; ++i) {
        AtspiHandle c = desktop.childAt(i);
        if (c.isValid() && !m_bridge->isSelfApp(c) && c.name() == en.appName) {
            app = c;
            break;
        }
    }
    if (!app.isValid())
        return {};

    AtspiHandle cur = app;
    if (!en.relPath.isEmpty()) {
        const QStringList segs = en.relPath.split(QLatin1Char('.'));
        for (const QString &s : segs) {
            bool ok = false;
            const int idx = s.toInt(&ok);
            if (!ok)
                return {};
            cur = cur.childAt(idx);
            if (!cur.isValid())
                return {};
        }
    }
    return QVariant::fromValue(cur);
}

void BookmarkStore::load()
{
    QSettings s;
    const QJsonDocument doc = QJsonDocument::fromJson(
        s.value(kSettingsKey).toByteArray());
    const QJsonArray arr = doc.array();
    for (const QJsonValue &v : arr) {
        const QJsonObject o = v.toObject();
        Entry en;
        en.label = o.value(QStringLiteral("label")).toString();
        en.appName = o.value(QStringLiteral("app")).toString();
        en.relPath = o.value(QStringLiteral("path")).toString();
        if (!en.appName.isEmpty())
            m_entries.append(en);
    }
}

void BookmarkStore::save() const
{
    QJsonArray arr;
    for (const Entry &en : m_entries) {
        QJsonObject o;
        o.insert(QStringLiteral("label"), en.label);
        o.insert(QStringLiteral("app"), en.appName);
        o.insert(QStringLiteral("path"), en.relPath);
        arr.append(o);
    }
    QSettings s;
    s.setValue(kSettingsKey, QJsonDocument(arr).toJson(QJsonDocument::Compact));
}

} // namespace a11y
