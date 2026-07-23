#include "EventMonitorModel.h"

#include "AtspiCore/AtspiBridge.h"
#include "AtspiCore/AtspiEventListener.h"

#include <QFile>
#include <QTextStream>

namespace a11y {

EventMonitorModel::EventMonitorModel(AtspiBridge *bridge, QObject *parent)
    : QAbstractListModel(parent)
    , m_bridge(bridge)
{
    if (m_bridge && m_bridge->eventListener()) {
        connect(m_bridge->eventListener(), &EventListener::event,
                this, &EventMonitorModel::onEvent);
    }
}

int EventMonitorModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_entries.size();
}

QHash<int, QByteArray> EventMonitorModel::roleNames() const
{
    return {
        {TimeRole, "time"},
        {TypeRole, "type"},
        {SourceNameRole, "sourceName"},
        {SourceRoleRole, "sourceRole"},
        {AppNameRole, "appName"},
        {DetailsRole, "details"},
        {HandleRole, "handle"},
    };
}

QVariant EventMonitorModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_entries.size())
        return {};
    const Entry &en = m_entries.at(index.row());
    switch (role) {
    case TimeRole:
        return en.timestamp.toString(QStringLiteral("HH:mm:ss.zzz"));
    case TypeRole:
        return en.type;
    case SourceNameRole:
        return en.sourceName;
    case SourceRoleRole:
        return en.sourceRole;
    case AppNameRole:
        return en.appName;
    case DetailsRole:
        return en.details;
    case HandleRole:
        return QVariant::fromValue(en.source);
    }
    return {};
}

void EventMonitorModel::setPaused(bool p)
{
    if (m_paused == p)
        return;
    m_paused = p;
    emit pausedChanged();
}

void EventMonitorModel::setIncludeSelf(bool v)
{
    if (m_includeSelf == v)
        return;
    m_includeSelf = v;
    emit includeSelfChanged();
}

void EventMonitorModel::setApplicationFilter(const QString &name)
{
    if (m_appFilter == name)
        return;
    m_appFilter = name;
    m_appFilterPid = -1;
    if (!name.isEmpty() && m_bridge) {
        AtspiHandle desktop = m_bridge->desktop();
        const gint n = desktop.childCount();
        for (gint i = 0; i < n; ++i) {
            AtspiHandle app = desktop.childAt(i);
            if (app.isValid() && app.name() == name) {
                m_appFilterPid = app.processId();
                break;
            }
        }
    }
    emit applicationFilterChanged();
}

QStringList EventMonitorModel::applicationNames() const
{
    QStringList out;
    if (!m_bridge)
        return out;
    AtspiHandle desktop = m_bridge->desktop();
    const gint n = desktop.childCount();
    for (gint i = 0; i < n; ++i) {
        AtspiHandle app = desktop.childAt(i);
        if (!app.isValid() || m_bridge->isSelfApp(app))
            continue;
        const QString name = app.name();
        if (!name.isEmpty() && !out.contains(name))
            out.append(name);
    }
    out.sort();
    return out;
}

void EventMonitorModel::setEventEnabled(const QString &name, bool on)
{
    if (!m_bridge || !m_bridge->eventListener())
        return;
    if (on)
        m_bridge->eventListener()->registerEvent(name);
    else
        m_bridge->eventListener()->deregisterEvent(name);
}

bool EventMonitorModel::isEventEnabled(const QString &name) const
{
    if (!m_bridge || !m_bridge->eventListener())
        return false;
    return m_bridge->eventListener()->registeredEvents().contains(name);
}

bool EventMonitorModel::isBuiltinEvent(const QString &name) const
{
    if (!m_bridge || !m_bridge->eventListener())
        return false;
    return m_bridge->eventListener()->isBuiltinEvent(name);
}

void EventMonitorModel::clear()
{
    if (m_entries.isEmpty())
        return;
    beginResetModel();
    m_entries.clear();
    endResetModel();
}

bool EventMonitorModel::saveToFile(const QUrl &fileUrl) const
{
    QFile f(fileUrl.isLocalFile() ? fileUrl.toLocalFile() : fileUrl.toString());
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;
    QTextStream ts(&f);
    for (const Entry &en : m_entries) {
        ts << en.timestamp.toString(QStringLiteral("HH:mm:ss.zzz")) << '\t'
           << en.type << '\t'
           << en.sourceName << '\t'
           << en.sourceRole << '\t'
           << en.appName << '\t'
           << en.details << '\n';
    }
    return true;
}

QString EventMonitorModel::appNameFor(const AtspiHandle &source)
{
    const qint32 pid = source.processId();
    if (pid > 0) {
        auto it = m_appNameCache.constFind(pid);
        if (it != m_appNameCache.constEnd())
            return it.value();
    }
    // Walk up to the application ancestor.
    QString name;
    AtspiHandle cur = source;
    for (int depth = 0; cur.isValid() && depth < 64; ++depth) {
        if (cur.isApplication()) {
            name = cur.name();
            break;
        }
        cur = cur.parent();
    }
    if (pid > 0)
        m_appNameCache.insert(pid, name);
    return name;
}

void EventMonitorModel::onEvent(const A11yEvent &e)
{
    if (m_paused || !m_bridge)
        return;
    if (!m_includeSelf && m_bridge->isSelfApp(e.source))
        return;
    if (m_appFilterPid > 0 && e.source.processId() != m_appFilterPid)
        return;

    Entry en;
    en.timestamp = e.timestamp;
    en.type = e.detail.isEmpty() ? e.type
                                 : e.type + QLatin1Char(':') + e.detail;
    en.sourceName = e.source.name();
    en.sourceRole = e.source.roleName();
    en.appName = appNameFor(e.source);
    en.details = QStringLiteral("detail1=%1 detail2=%2")
                     .arg(e.detail1)
                     .arg(e.detail2);
    const QString any = e.anyData.toString();
    if (!any.isEmpty())
        en.details += QStringLiteral(" data=") + any;
    en.source = e.source;

    if (m_entries.size() >= kCap) {
        beginRemoveRows({}, 0, kTrimBatch - 1);
        m_entries.erase(m_entries.begin(), m_entries.begin() + kTrimBatch);
        endRemoveRows();
    }
    beginInsertRows({}, m_entries.size(), m_entries.size());
    m_entries.append(std::move(en));
    endInsertRows();
}

} // namespace a11y
