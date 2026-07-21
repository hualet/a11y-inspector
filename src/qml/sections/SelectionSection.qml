import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import "../components"
import A11yInspector 1.0

// Selection interface: count and ops.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Selection")
    visible: inspector && inspector.hasSelection

    signal selectChild(int i)
    signal deselectChild(int i)
    signal selectAll()
    signal clearSelection()

    KVRow { k: qsTr("Selected children"); v: inspector ? inspector.selectedCount : 0 }

    RowLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingSm

        QQC2.Label {
            text: qsTr("Child index")
            color: Theme.textSecondary
            font.pixelSize: Theme.fontLabel
            Layout.preferredWidth: 120
        }

        QQC2.SpinBox {
            id: childIdx
            from: 0
            to: 100000
            editable: true
        }
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingSm

        QQC2.Button { text: qsTr("Select"); onClicked: box.selectChild(childIdx.value) }
        QQC2.Button { text: qsTr("Deselect"); onClicked: box.deselectChild(childIdx.value) }
        QQC2.Button { text: qsTr("Select all"); onClicked: box.selectAll() }
        QQC2.Button { text: qsTr("Clear"); onClicked: box.clearSelection() }
        Item { Layout.fillWidth: true }
    }
}
