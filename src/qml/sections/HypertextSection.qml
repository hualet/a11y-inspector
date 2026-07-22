import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import "../components"
import A11yInspector 1.0

// Hypertext interface: hyperlinks inside text content, with anchors, URIs
// and jump-to-target.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Hypertext")
    visible: inspector && inspector.hypertext.available

    signal revealRequested(var handle)

    ColumnLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingSm

        Repeater {
            model: inspector ? inspector.hypertext.links : []
            delegate: RowLayout {
                required property var modelData
                Layout.fillWidth: true
                spacing: Theme.spacingSm

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 0
                    QQC2.Label {
                        text: modelData.name.length > 0
                              ? modelData.name
                              : qsTr("%1–%2").arg(modelData.startIndex).arg(modelData.endIndex)
                        color: Theme.textPrimary
                        font.pixelSize: Theme.fontBody
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }
                    QQC2.Label {
                        visible: (modelData.uri || "").length > 0
                        text: modelData.uri
                        color: Theme.textMuted
                        font.pixelSize: Theme.fontCaption
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }
                }

                D.ToolButton {
                    implicitWidth: 24
                    implicitHeight: 24
                    flat: true
                    visible: modelData.handle !== undefined
                    contentItem: QQC2.Label {
                        text: "↗"
                        color: Theme.textSecondary
                        font.pixelSize: Theme.fontBody
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                    onClicked: box.revealRequested(modelData.handle)
                }
            }
        }

        QQC2.Label {
            visible: inspector && inspector.hypertext.links.length === 0
            text: qsTr("(no links)")
            color: Theme.textMuted
            font.pixelSize: Theme.fontCaption
            Layout.fillWidth: true
        }
    }
}
