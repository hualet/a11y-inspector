import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import org.deepin.dtk

ApplicationWindow {
    id: root
    width: 1280
    height: 800
    visible: true
    title: qsTr("a11y-inspector")

    // Three-pane layout: tree | interface viewer (top) + (bottom panel reserved for future)
    SplitView {
        id: split
        anchors.fill: parent
        orientation: Qt.Horizontal

        TreePanel {
            id: treePanel
            SplitView.preferredWidth: 360
            SplitView.minimumWidth: 220
            model: _treeModel
            onSelected: (handle) => {
                _inspector.setAccessible(handle)
                if (_inspector.hasComponent) {
                    _highlighter.highlight(_inspector.screenExtents())
                }
            }
        }

        InterfacePanel {
            id: interfacePanel
            SplitView.fillWidth: true
            SplitView.minimumWidth: 360
            inspector: _inspector
            onHighlightRequested: {
                if (_inspector.hasComponent)
                    _highlighter.highlight(_inspector.screenExtents())
            }
            onInvokeAction: (idx) => _inspector.invokeAction(idx)
            onSetValue: (v) => _inspector.setValue(v)
            onSelectChild: (i) => _inspector.selectChild(i)
            onDeselectChild: (i) => _inspector.deselectChild(i)
            onSelectAll: _inspector.selectAll()
            onClearSelection: _inspector.clearSelection()
        }
    }

    // Status bar
    footer: ToolBar {
        RowLayout {
            anchors.fill: parent
            Label {
                text: _inspector.hasAccessible
                      ? qsTr("%1 — %2").arg(_inspector.name).arg(_inspector.roleName)
                      : qsTr("No selection")
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
            Label {
                text: _bridge ? qsTr("AT-SPI ready") : qsTr("AT-SPI unavailable")
                color: _bridge ? palette.text : palette.placeholderText
            }
        }
    }
}
