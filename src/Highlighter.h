// Highlighter: draws a transient semi-transparent red rectangle over a screen
// rect to indicate the selected accessible's on-screen position. Implemented
// as a frameless, always-on-top, input-transparent QQuickWindow.
#pragma once

#include <QObject>
#include <QRectF>
#include <QColor>
#include <QPointer>
#include <QTimer>

class QQuickView;

namespace a11y {

class Highlighter : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QColor fillColor READ fillColor WRITE setFillColor NOTIFY colorChanged)
    Q_PROPERTY(QColor borderColor READ borderColor WRITE setBorderColor NOTIFY colorChanged)
    Q_PROPERTY(int durationMs READ durationMs WRITE setDurationMs NOTIFY durationChanged)
public:
    explicit Highlighter(QObject *parent = nullptr);
    ~Highlighter() override;

    QColor fillColor() const { return m_fill; }
    void setFillColor(const QColor &c);
    QColor borderColor() const { return m_border; }
    void setBorderColor(const QColor &c);
    int durationMs() const { return m_duration; }
    void setDurationMs(int ms);

    // Show the highlight over the given screen-space rect (in physical px).
    // Any previous highlight is replaced.
    Q_INVOKABLE void highlight(const QRectF &rect);

signals:
    void colorChanged();
    void durationChanged();

private:
    void teardown();

    QColor m_fill{0xff, 0x00, 0x00, 0x6f};
    QColor m_border{0xff, 0x00, 0x00, 0xff};
    int m_duration = 500;
    QPointer<QQuickView> m_view;
    QTimer *m_timer = nullptr;
};

} // namespace a11y
