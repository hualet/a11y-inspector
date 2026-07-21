import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import "sections"

// Right pane: per-interface inspector of the currently selected accessible.
// Each interface is a collapsible section; only enabled ones are populated.
Pane {
    id: root
    property var inspector: null

    signal highlightRequested()
    signal invokeAction(int idx)
    signal setValue(real v)
    signal selectChild(int i)
    signal deselectChild(int i)
    signal selectAll()
    signal clearSelection()

    ScrollView {
        anchors.fill: parent
        clip: true

        ColumnLayout {
            width: parent.width
            spacing: 4

            // Header
            Pane {
                Layout.fillWidth: true
                background: Rectangle { color: palette.window }
                RowLayout {
                    width: parent.width
                    Label {
                        text: inspector && inspector.hasAccessible
                              ? qsTr("%1 (%2)").arg(inspector.name).arg(inspector.roleName)
                              : qsTr("No accessible selected")
                        font.bold: true
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }
                    Button {
                        text: qsTr("Highlight")
                        enabled: inspector && inspector.hasComponent
                        onClicked: root.highlightRequested()
                    }
                }
            }

            AccessibleSection { inspector: root.inspector; Layout.fillWidth: true }
            ApplicationSection { inspector: root.inspector; Layout.fillWidth: true }
            ActionSection {
                inspector: root.inspector
                Layout.fillWidth: true
                onInvokeAction: (i) => root.invokeAction(i)
            }
            ComponentSection { inspector: root.inspector; Layout.fillWidth: true }
            TextSection { inspector: root.inspector; Layout.fillWidth: true }
            ValueSection {
                inspector: root.inspector
                Layout.fillWidth: true
                onSetValue: (v) => root.setValue(v)
            }
            SelectionSection {
                inspector: root.inspector
                Layout.fillWidth: true
                onSelectChild: (i) => root.selectChild(i)
                onDeselectChild: (i) => root.deselectChild(i)
                onSelectAll: root.selectAll()
                onClearSelection: root.clearSelection()
            }
        }
    }
}
