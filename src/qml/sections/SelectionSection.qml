import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import "../components"
import A11yInspector 1.0

// Selection interface: selected count, selectable children with two-way
// checkboxes (first 50), select-all/clear for multiselectable containers.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Selection")
    visible: inspector && inspector.selection.available

    signal selectChild(int i)
    signal deselectChild(int i)
    signal selectAll()
    signal clearSelection()

    KVRow { k: qsTr("Selected children"); v: inspector ? inspector.selection.selectedCount : 0 }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 2
        Repeater {
            model: inspector ? inspector.selection.children : []
            delegate: D.CheckBox {
                required property var modelData
                Layout.fillWidth: true
                text: modelData.name.length > 0
                      ? qsTr("%1 (%2)").arg(modelData.name).arg(modelData.index)
                      : qsTr("(child %1)").arg(modelData.index)
                checked: modelData.selected
                // Model refreshes on selectionChanged; only act on user input.
                onClicked: {
                    if (checked)
                        box.selectChild(modelData.index)
                    else
                        box.deselectChild(modelData.index)
                }
            }
        }
    }

    QQC2.Label {
        visible: inspector && inspector.selection.children.length === 0
        text: qsTr("(no selectable children)")
        color: Theme.textMuted
        font.pixelSize: Theme.fontCaption
        Layout.fillWidth: true
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingSm

        D.Button {
            text: qsTr("Select all")
            enabled: inspector && inspector.selection.multiselectable
            onClicked: box.selectAll()
        }
        D.Button {
            text: qsTr("Clear")
            enabled: inspector && inspector.selection.multiselectable
            onClicked: box.clearSelection()
        }
        Item { Layout.fillWidth: true }
    }
}
