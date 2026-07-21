import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import "../components"
import A11yInspector 1.0

// Text interface: read-only text content, length and caret.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Text")
    visible: inspector && inspector.text.available

    KVRow { k: qsTr("Character count"); v: inspector ? inspector.text.characterCount : "" }
    KVRow { k: qsTr("Caret offset"); v: inspector ? inspector.text.caretOffset : "" }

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

            D.TextArea {
                readOnly: true
                text: inspector ? inspector.text.text : ""
                color: Theme.textPrimary
                font.pixelSize: Theme.fontCaption
                font.family: Theme.fontMono
                wrapMode: QQC2.TextArea.Wrap
                background: null
            }
        }
    }
}
