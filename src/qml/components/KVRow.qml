import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2
import A11yInspector 1.0

// Key/value row used by the interface inspector sections. `k` is left-aligned
// in a fixed-width column (theme tokens, label style); `v` fills the rest.
// When `wrap` is true the value wraps instead of eliding — for descriptions
// and help text that can be long.
RowLayout {
    id: root

    property string k: ""
    property string v: ""
    property bool wrap: false
    property int keyWidth: 120
    property color keyColor: Theme.textSecondary
    property color valueColor: Theme.textPrimary
    property string valueFontFamily: Theme.fontSans

    Layout.fillWidth: true
    spacing: Theme.spacingSm

    QQC2.Label {
        text: root.k
        color: root.keyColor
        font.pixelSize: Theme.fontLabel
        Layout.preferredWidth: root.keyWidth
        elide: Text.ElideRight
    }

    QQC2.Label {
        text: root.v
        color: root.valueColor
        font.pixelSize: Theme.fontBody
        font.family: root.valueFontFamily
        Layout.fillWidth: true
        wrapMode: root.wrap ? Text.WordWrap : Text.ElideRight
        elide: root.wrap ? Text.ElideNone : Text.ElideRight
    }
}
