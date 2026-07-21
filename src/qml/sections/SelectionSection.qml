import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Selection interface: count and ops.
GroupBox {
    id: box
    property var inspector: null
    title: qsTr("Selection")
    visible: inspector && inspector.hasSelection
    Layout.fillWidth: true

    signal selectChild(int i)
    signal deselectChild(int i)
    signal selectAll()
    signal clearSelection()

    ColumnLayout {
        width: box.availableWidth
        spacing: 4

        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("Selected children"); color: palette.placeholderText; Layout.preferredWidth: 130 }
            Label { text: inspector ? inspector.selectedCount : 0 }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 6
            Label { text: qsTr("Child index") }
            SpinBox { id: childIdx; from: 0; to: 100000; editable: true }
        }
        RowLayout {
            Layout.fillWidth: true
            spacing: 6
            Button { text: qsTr("Select"); onClicked: box.selectChild(childIdx.value) }
            Button { text: qsTr("Deselect"); onClicked: box.deselectChild(childIdx.value) }
            Button { text: qsTr("Select all"); onClicked: box.selectAll() }
            Button { text: qsTr("Clear"); onClicked: box.clearSelection() }
        }
    }
}
