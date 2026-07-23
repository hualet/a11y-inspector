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
    property var currentIndex: null
    signal selected(var handle)

    // Expand ancestors, select and scroll to the node for `handle`
    // (jump-to-node from inspector sections). Returns false when the
    // handle can't be reached in the tree.
    function reveal(handle) {
        if (!root.model || !handle)
            return false
        const chain = root.model.indexChainForHandle(handle)
        if (!chain || chain.length === 0)
            return false
        for (let i = 0; i < chain.length - 1; ++i) {
            const vr = viewRowOf(chain[i])
            if (vr < 0)
                return false
            tree.expand(vr)
        }
        const target = chain[chain.length - 1]
        const targetRow = viewRowOf(target)
        if (targetRow < 0)
            return false
        root.currentIndex = target
        tree.selectionModel.setCurrentIndex(target, ItemSelectionModel.ClearAndSelect)
        tree.positionViewAtRow(targetRow, TableView.Contain)
        root.selected(handle)
        return true
    }

    // Drop the current node's fetched children and re-expand (Refresh Node).
    function refreshCurrent() {
        if (!root.model || !root.currentIndex)
            return
        const idx = root.currentIndex
        root.model.refreshChildren(idx)
        const vr = viewRowOf(idx)
        if (vr >= 0) {
            tree.collapse(vr)
            tree.expand(vr)
        }
    }

    function viewRowOf(modelIdx) {
        for (let r = 0; r < tree.rows; ++r) {
            if (tree.modelIndex(r, 0) == modelIdx)
                return r
        }
        return -1
    }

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
                // Needs active focus for its built-in key navigation
                // (Left/Right collapse/expand); taken on row click.
                focus: true

                selectionModel: ItemSelectionModel { model: root.model }

                delegate: QQC2.TreeViewDelegate {
                    id: td
                    width: tree.width
                    // Comfortable but not airy row height — between the
                    // default (~40) and the too-dense 28 we tried before.
                    implicitHeight: 32
                    indentation: 16
                    leftMargin: 8

                    readonly property bool isSelected: tree.selectionModel
                        ? tree.selectionModel.isSelected(tree.index(td.row, 0, td.parentIndex))
                        : false

                    background: Rectangle {
                        radius: Theme.radiusSm
                        color: td.isSelected
                               ? Theme.selectionFill
                               : td.hovered ? Theme.rowHover : "transparent"
                    }

                    // Null on purpose: QQuickTreeViewDelegate installs its own
                    // TapHandler on any non-null indicator, and here that
                    // handler swallows indicator taps without ever toggling
                    // the row. The arrow is drawn in the contentItem instead
                    // and the row-wide TapHandler below toggles by position.
                    indicator: null

                    contentItem: RowLayout {
                        spacing: Theme.spacingSm

                        // Indent spacer with the disclosure arrow at its end.
                        Item {
                            Layout.preferredWidth: td.depth * td.indentation + 16
                            Layout.fillHeight: true

                            QQC2.Label {
                                anchors.right: parent.right
                                width: 16
                                height: parent.height
                                visible: td.hasChildren
                                text: td.expanded ? "▾" : "▸"
                                color: td.isSelected ? Theme.selectionForeground : Theme.textMuted
                                font.pixelSize: Theme.fontLabel
                                verticalAlignment: Text.AlignVCenter
                                horizontalAlignment: Text.AlignHCenter
                            }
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

                    // clicked() carries no position, so selection and
                    // expand/collapse are both handled here: a tap on the
                    // disclosure arrow column toggles the row, a tap anywhere
                    // else selects it.
                    TapHandler {
                        onTapped: (ep) => {
                            tree.forceActiveFocus()
                            const arrowX = td.leftPadding + td.depth * td.indentation
                            if (td.hasChildren
                                    && ep.position.x >= arrowX - 2
                                    && ep.position.x <= arrowX + 18) {
                                tree.toggleExpanded(td.row)
                                return
                            }
                            const idx = tree.index(td.row, 0, td.parentIndex)
                            tree.selectionModel.select(idx, ItemSelectionModel.ClearAndSelect)
                            root.currentIndex = idx
                            if (model.handle !== undefined)
                                root.selected(model.handle)
                        }
                    }
                }
            }
        }
    }
}
