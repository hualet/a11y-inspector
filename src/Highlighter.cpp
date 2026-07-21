#include "Highlighter.h"

#include <QQuickView>
#include <QQuickItem>
#include <QTimer>
#include <QGuiApplication>
#include <QScreen>
#include <QQmlContext>
#include <QUrl>

namespace a11y {

Highlighter::Highlighter(QObject *parent)
    : QObject(parent)
    , m_timer(new QTimer(this))
{
    m_timer->setSingleShot(true);
    connect(m_timer, &QTimer::timeout, this, &Highlighter::teardown);
}

Highlighter::~Highlighter() { teardown(); }

void Highlighter::setFillColor(const QColor &c)
{
    if (m_fill == c) return;
    m_fill = c;
    emit colorChanged();
}
void Highlighter::setBorderColor(const QColor &c)
{
    if (m_border == c) return;
    m_border = c;
    emit colorChanged();
}
void Highlighter::setDurationMs(int ms)
{
    if (m_duration == ms) return;
    m_duration = ms;
    emit durationChanged();
}

void Highlighter::highlight(const QRectF &rect)
{
    if (!rect.isValid() || rect.isEmpty()) {
        teardown();
        return;
    }
    teardown();

    auto *view = new QQuickView;
    view->setColor(Qt::transparent);
    view->setFlag(Qt::FramelessWindowHint);
    view->setFlag(Qt::Tool);
    view->setFlag(Qt::WindowStaysOnTopHint);
    view->setFlag(Qt::WindowDoesNotAcceptFocus);
    // Let clicks pass through to the underlying app.
    view->setFlag(Qt::WindowTransparentForInput);

    // Use device-independent geometry; convert physical rect to logical via
    // the screen's devicePixelRatio where the rect lives.
    QScreen *screen = QGuiApplication::primaryScreen();
    qreal dpr = screen ? screen->devicePixelRatio() : 1.0;
    QRectF logical(rect.x() / dpr, rect.y() / dpr, rect.width() / dpr, rect.height() / dpr);
    view->setGeometry(logical.toRect());

    view->rootContext()->setContextProperty("_fillColor", m_fill);
    view->rootContext()->setContextProperty("_borderColor", m_border);
    view->setSource(QUrl(QStringLiteral("qrc:/qt/qml/A11yInspector/src/qml/HighlightOverlay.qml")));

    view->show();
    m_view = view;
    m_timer->start(m_duration);
}

void Highlighter::teardown()
{
    m_timer->stop();
    if (m_view) {
        m_view->hide();
        m_view->deleteLater();
        m_view = nullptr;
    }
}

} // namespace a11y
