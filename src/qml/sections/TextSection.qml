import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import "../components"
import A11yInspector 1.0

// Text interface: read-only text content, length and caret.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Text")
    visible: inspector && inspector.hasText

    KVRow { k: qsTr("Character count"); v: inspector ? inspector.characterCount : "" }
    KVRow { k: qsTr("Caret offset"); v: inspector ? inspector.caretOffset : "" }

    QQC2.Label {
        text: qsTr("Content")
        color: Theme.textSecondary
        font.pixelSize: Theme.fontLabel
        font.weight: Theme.fontWeightMedium
        Layout.fillWidth: true
        Layout.topMargin: Theme.spacingXs
    }

    Rectangle {
        Layout.fillWidth: true
        Layout.preferredHeight: 140
        radius: Theme.radiusSm
        color: Theme.codeBg
        border.width: 1
        border.color: Theme.border

        QQC2.ScrollView {
            anchors.fill: parent
            anchors.margins: 8
            clip: true

            QQC2.TextArea {
                readOnly: true
                text: inspector ? inspector.text : ""
                color: Theme.textPrimary
                font.family: Theme.fontMono
                font.pixelSize: Theme.fontCaption
                wrapMode: QQC2.TextArea.Wrap
                background: null
            }
        }
    }
}
