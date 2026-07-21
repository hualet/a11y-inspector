import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import A11yInspector 1.0

// Left pane: the AT-SPI accessibility tree. Lazy-expand via the model's
// canFetchMore/fetchMore (Qt handles that automatically when the delegate
// expands a row with hasChildren). Themed to match the DTK sidebar look:
// rounded selection pill, accent foreground on the selected row, muted
// role/child-count annotations.
Item {
    id: root

    property var model: null
    signal selected(var handle)

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // Section header.
        RowLayout {
            Layout.fillWidth: true
            Layout.leftMargin: Theme.spacingMd
            Layout.rightMargin: Theme.spacingMd
            Layout.topMargin: Theme.spacingSm
            Layout.bottomMargin: Theme.spacingXs
            spacing: Theme.spacingSm

            QQC2.Label {
                text: qsTr("Accessibility Tree")
                color: Theme.textStrong
                font.pixelSize: Theme.fontTitle
                font.weight: Theme.fontWeightSemiBold
                Layout.fillWidth: true
            }

            QQC2.Label {
                visible: _bridge
                text: qsTr("live")
                color: Theme.textMuted
                font.pixelSize: Theme.fontCaption
            }
        }

        D.ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            TreeView {
                id: tree
                model: root.model
                clip: true

                selectionModel: ItemSelectionModel { model: root.model }

                delegate: QQC2.TreeViewDelegate {
                    id: td
                    width: tree.width
                    // Comfortable but not airy row height — between the
                    // default (~40) and the too-dense 28 we tried before.
                    implicitHeight: 32

                    readonly property bool isSelected: tree.selectionModel
                        ? tree.selectionModel.isSelected(tree.index(td.row, 0, td.parentIndex))
                        : false

                    background: Rectangle {
                        radius: Theme.radiusSm
                        color: td.isSelected
                               ? Theme.selectionFill
                               : td.hovered ? Theme.rowHover : "transparent"
                    }

                    // Custom-styled disclosure indicator. Keeping the built-in
                    // indicator (rather than nulling it) preserves the
                    // click-to-toggle behavior; we only restyle it so there's
                    // no doubled arrow.
                    indicator: QQC2.Label {
                        x: td.leftPadding + (td.depth * td.indentation)
                        y: parent.y + (parent.height - height) / 2
                        visible: td.hasChildren
                        text: td.expanded ? "▾" : "▸"
                        color: td.isSelected ? Theme.selectionForeground : Theme.textMuted
                        font.pixelSize: Theme.fontLabel
                        verticalAlignment: Text.AlignVCenter
                        horizontalAlignment: Text.AlignHCenter
                        width: 16
                    }

                    contentItem: RowLayout {
                        spacing: Theme.spacingSm

                        // Indent spacer aligned with the indicator column.
                        Item {
                            Layout.preferredWidth: td.depth * td.indentation + 16
                        }

                        QQC2.Label {
                            text: model.name ?? ""
                            color: td.isSelected ? Theme.selectionForeground : Theme.textPrimary
                            font.pixelSize: Theme.fontBody
                            elide: Text.ElideRight
                            Layout.fillWidth: true
                        }

                        QQC2.Label {
                            text: model.roleName ?? ""
                            color: td.isSelected ? Theme.withAlpha(Theme.selectionForeground, 0.8)
                                                 : Theme.textSecondary
                            font.pixelSize: Theme.fontCaption
                            elide: Text.ElideRight
                        }

                        QQC2.Label {
                            text: model.childCount ?? 0
                            color: td.isSelected ? Theme.withAlpha(Theme.selectionForeground, 0.8)
                                                 : Theme.textMuted
                            font.pixelSize: Theme.fontCaption
                            Layout.rightMargin: Theme.spacingMd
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
}
