import QtQuick

// Translucent red highlight box. Loaded into a frameless, input-transparent
// QQuickWindow by Highlighter. _fillColor / _borderColor are injected via
// root context.
Item {
    Rectangle {
        anchors.fill: parent
        color: _fillColor
        border.color: _borderColor
        border.width: 2
        radius: 2
    }
}
