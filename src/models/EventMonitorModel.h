// EventMonitorModel: capped live log of AT-SPI events for the Event Monitor
// panel. Dynamic event registration is forwarded to the bridge's
// EventListener; rows can be filtered by owning application.
#pragma once

#include <QAbstractListModel>
#include <QDateTime>
#include <QHash>
#include <QList>
#include <QUrl>

#include "AtspiCore/AtspiHandle.h"

namespace a11y {

class AtspiBridge;
struct A11yEvent;

class EventMonitorModel : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(bool paused READ paused WRITE setPaused NOTIFY pausedChanged)
    Q_PROPERTY(bool includeSelf READ includeSelf WRITE setIncludeSelf NOTIFY includeSelfChanged)
    Q_PROPERTY(QString applicationFilter READ applicationFilter WRITE setApplicationFilter NOTIFY applicationFilterChanged)

public:
    enum Roles {
        TimeRole = Qt::UserRole + 1,   // "HH:mm:ss.zzz"
        TypeRole,                      // full event type incl. property detail
        SourceNameRole,
        SourceRoleRole,
        AppNameRole,
        DetailsRole,                   // detail1/detail2 + any_data
        HandleRole,                    // source AtspiHandle (for jump-to-source)
    };
    Q_ENUM(Roles)

    explicit EventMonitorModel(AtspiBridge *bridge, QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    bool paused() const { return m_paused; }
    void setPaused(bool p);
    bool includeSelf() const { return m_includeSelf; }
    void setIncludeSelf(bool v);
    QString applicationFilter() const { return m_appFilter; }
    void setApplicationFilter(const QString &name);

    // Desktop children (application) names, minus ourselves. Re-read on every
    // call so the QML combo can refresh when opened.
    Q_INVOKABLE QStringList applicationNames() const;

    // Dynamic registration, forwarded to the shared EventListener.
    Q_INVOKABLE void setEventEnabled(const QString &name, bool on);
    Q_INVOKABLE bool isEventEnabled(const QString &name) const;
    // Builtin registrations (tree/inspector depend on them) can't be toggled.
    Q_INVOKABLE bool isBuiltinEvent(const QString &name) const;

    Q_INVOKABLE void clear();
    // Write the current log as TSV (time, type, source, role, app, details).
    Q_INVOKABLE bool saveToFile(const QUrl &fileUrl) const;

signals:
    void pausedChanged();
    void includeSelfChanged();
    void applicationFilterChanged();

private:
    void onEvent(const a11y::A11yEvent &e);
    QString appNameFor(const a11y::AtspiHandle &source);

    struct Entry {
        QDateTime timestamp;
        QString type;
        QString sourceName;
        QString sourceRole;
        QString appName;
        QString details;
        AtspiHandle source;
    };

    AtspiBridge *m_bridge = nullptr;
    QList<Entry> m_entries;
    bool m_paused = false;
    bool m_includeSelf = false;
    QString m_appFilter;
    qint32 m_appFilterPid = -1; // -1 = no filter
    QHash<qint32, QString> m_appNameCache; // pid -> application name

    static constexpr int kCap = 2000;
    static constexpr int kTrimBatch = 200;
};

} // namespace a11y
