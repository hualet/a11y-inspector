import QtQuick
import QtQuick.Controls as QQC2
import A11yInspector 1.0

// Compact tag/chip used for states, attributes, and other enumerable labels.
// Padded rounded rect on a soft neutral surface; tone can be overridden.
Rectangle {
    id: root

    property string text: ""
    property color background: Theme.neutralSoft
    property color foreground: Theme.textSecondary
    property string fontFamily: Theme.fontMono

    color: background
    radius: Theme.radiusSm
    implicitWidth: label.implicitWidth + 12
    implicitHeight: label.implicitHeight + 6

    QQC2.Label {
        id: label
        anchors.centerIn: parent
        text: root.text
        color: root.foreground
        font.pixelSize: Theme.fontCaption
        font.family: root.fontFamily
    }
}
