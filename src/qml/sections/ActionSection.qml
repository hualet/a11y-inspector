import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Action interface: list actions and invoke them.
GroupBox {
    id: box
    property var inspector: null
    title: qsTr("Action")
    visible: inspector && inspector.hasAction
    Layout.fillWidth: true

    signal invokeAction(int idx)

    ColumnLayout {
        width: box.availableWidth
        spacing: 2

        Repeater {
            model: inspector ? inspector.actions : []
            delegate: RowLayout {
                Layout.fillWidth: true
                spacing: 6
                Label { text: modelData.name; Layout.fillWidth: true; elide: Text.ElideRight }
                Label { text: modelData.keyBinding; color: palette.placeholderText }
                Button {
                    text: qsTr("Invoke")
                    onClicked: box.invokeAction(index)
                }
            }
        }
        Label {
            visible: inspector && inspector.actions.length === 0
            text: qsTr("(no actions)")
            color: palette.placeholderText
        }
    }
}
