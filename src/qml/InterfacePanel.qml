import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import "sections"
import "components"
import A11yInspector 1.0

// Right pane: per-interface inspector of the currently selected accessible.
// Each interface is a SectionCard; only enabled ones are populated.
Item {
    id: root

    property var inspector: null

    signal highlightRequested()
    signal highlightRange(int start, int end)
    signal revealRequested(var handle)
    signal invokeAction(int idx)
    signal setValue(real v)
    signal selectChild(int i)
    signal deselectChild(int i)
    signal selectAll()
    signal clearSelection()

    D.ScrollView {
        id: scroll

        anchors.fill: parent
        clip: true

        ColumnLayout {
            // DTK's ScrollView sizes its content parent to the content's
            // implicit width, so parent.width is NOT the viewport width —
            // bind to availableWidth to actually fill the pane.
            width: scroll.availableWidth
            spacing: Theme.sectionGap

            // Header.
            ColumnLayout {
                Layout.fillWidth: true
                Layout.leftMargin: Theme.pagePadding
                Layout.rightMargin: Theme.pagePadding
                Layout.topMargin: Theme.spacingLg
                spacing: Theme.spacingXs

                RowLayout {
                    Layout.fillWidth: true
                    spacing: Theme.spacingSm

                    QQC2.Label {
                        text: inspector && inspector.hasAccessible
                              ? (inspector.accessible.name || qsTr("(unnamed)"))
                              : qsTr("No accessible selected")
                        color: Theme.textStrong
                        font.pixelSize: Theme.fontHeading
                        font.weight: Theme.fontWeightSemiBold
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }

                    D.RecommandButton {
                        text: qsTr("Highlight")
                        enabled: inspector && inspector.component.available
                        onClicked: root.highlightRequested()
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: Theme.spacingSm

                    StateChip {
                        visible: inspector && inspector.hasAccessible
                        text: inspector ? inspector.accessible.roleName : ""
                        background: Theme.accentSurface
                        foreground: Theme.accentForeground
                        fontFamily: Theme.fontSans
                    }

                    QQC2.Label {
                        visible: inspector && inspector.hasAccessible && inspector.accessible.localizedRoleName.length > 0
                        text: inspector ? inspector.accessible.localizedRoleName : ""
                        color: Theme.textSecondary
                        font.pixelSize: Theme.fontLabel
                        elide: Text.ElideRight
                        Layout.fillWidth: true
                    }

                    QQC2.Label {
                        visible: !(inspector && inspector.hasAccessible)
                        text: qsTr("Select a node from the tree to inspect its interfaces.")
                        color: Theme.textMuted
                        font.pixelSize: Theme.fontLabel
                        Layout.fillWidth: true
                    }
                }
            }

            // Sections.
            ColumnLayout {
                Layout.fillWidth: true
                Layout.leftMargin: Theme.pagePadding
                Layout.rightMargin: Theme.pagePadding
                Layout.bottomMargin: Theme.pagePadding
                spacing: Theme.sectionGap

                AccessibleSection {
                    inspector: root.inspector
                    onRevealRequested: (h) => root.revealRequested(h)
                }
                ApplicationSection { inspector: root.inspector }
                DocumentSection { inspector: root.inspector }
                ComponentSection { inspector: root.inspector }
                ImageSection { inspector: root.inspector }
                ActionSection {
                    inspector: root.inspector
                    onInvokeAction: (i) => root.invokeAction(i)
                }
                TextSection {
                    inspector: root.inspector
                    onHighlightRange: (s, e) => root.highlightRange(s, e)
                }
                EditableTextSection { inspector: root.inspector }
                HypertextSection {
                    inspector: root.inspector
                    onRevealRequested: (h) => root.revealRequested(h)
                }
                ValueSection {
                    inspector: root.inspector
                    onSetValue: (v) => root.setValue(v)
                }
                TableSection {
                    inspector: root.inspector
                    onRevealRequested: (h) => root.revealRequested(h)
                }
                TableCellSection {
                    inspector: root.inspector
                    onRevealRequested: (h) => root.revealRequested(h)
                }
                SelectionSection {
                    inspector: root.inspector
                    onSelectChild: (i) => root.selectChild(i)
                    onDeselectChild: (i) => root.deselectChild(i)
                    onSelectAll: root.selectAll()
                    onClearSelection: root.clearSelection()
                }
            }
        }
    }
}
