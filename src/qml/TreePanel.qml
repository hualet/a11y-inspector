import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Left pane: the AT-SPI accessibility tree. Lazy-expand via the model's
// canFetchMore/fetchMore (Qt handles that automatically when the delegate
// expands a row with hasChildren).
Pane {
    id: root
    property var model: null
    signal selected(var handle)

    background: Rectangle { color: palette.base }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        Label {
            text: qsTr("Accessibility Tree")
            padding: 8
            font.bold: true
            Layout.fillWidth: true
            background: Rectangle { color: palette.window }
        }

        TreeView {
            id: tree
            Layout.fillWidth: true
            Layout.fillHeight: true
            model: root.model
            clip: true

            selectionModel: ItemSelectionModel { model: root.model }

            delegate: TreeViewDelegate {
                id: td
                width: tree.width

                contentItem: RowLayout {
                    spacing: 6
                    Label {
                        text: model.name ?? ""
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }
                    Label {
                        text: model.roleName ?? ""
                        color: palette.placeholderText
                        font.italic: true
                        elide: Text.ElideRight
                    }
                    Label {
                        text: model.childCount ?? 0
                        color: palette.placeholderText
                        Layout.alignment: Qt.AlignRight
                    }
                }

                onClicked: {
                    const idx = tree.index(td.row, 0, td.parentIndex)
                    tree.selectionModel.select(idx, ItemSelectionModel.ClearAndSelect)
                    if (model.handle !== undefined)
                        root.selected(model.handle)
                }

                onDoubleClicked: {
                    if (model.handle !== undefined)
                        root.selected(model.handle)
                }
            }
        }
    }
}
