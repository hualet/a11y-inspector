import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import "../components"
import A11yInspector 1.0

// Action interface: list actions and invoke them.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Action")
    visible: inspector && inspector.action.available

    signal invokeAction(int idx)

    ColumnLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingSm

        Repeater {
            model: inspector ? inspector.action.actions : []
            delegate: RowLayout {
                Layout.fillWidth: true
                spacing: Theme.spacingSm

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 0
                    QQC2.Label {
                        text: modelData.name
                        color: Theme.textPrimary
                        font.pixelSize: Theme.fontBody
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }
                    QQC2.Label {
                        visible: (modelData.keyBinding || "").length > 0
                        text: modelData.keyBinding
                        color: Theme.textMuted
                        font.pixelSize: Theme.fontCaption
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }
                }

                D.Button {
                    text: qsTr("Invoke")
                    onClicked: box.invokeAction(index)
                }
            }
        }

        QQC2.Label {
            visible: inspector && inspector.action.actions.length === 0
            text: qsTr("(no actions)")
            color: Theme.textMuted
            font.pixelSize: Theme.fontCaption
            Layout.fillWidth: true
        }
    }
}
