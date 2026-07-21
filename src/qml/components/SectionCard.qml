import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import A11yInspector 1.0

// Card container for an interface section. Collapsible via the optional
// header toggle; body content is supplied through the default `contentData`
// slot. Mirrors the SectionCard pattern from the UOS design skill demo but
// trimmed to what a11y-inspector needs (no subtitle, optional collapse).
QQC2.Control {
    id: root

    property string title: ""
    property bool collapsible: false
    property bool expanded: true
    default property alias contentData: body.data

    visible: true
    implicitWidth: 320
    implicitHeight: contentItem.implicitHeight + topPadding + bottomPadding
    padding: Theme.cardPadding
    Layout.fillWidth: true

    background: Rectangle {
        radius: Theme.radiusLg
        color: Theme.cardBg
        border.width: 1
        border.color: Theme.border
    }

    contentItem: GridLayout {
        columns: 1
        columnSpacing: 0
        rowSpacing: Theme.cardSectionGap

        // Header row.
        RowLayout {
            Layout.fillWidth: true
            spacing: Theme.spacingSm

            QQC2.Label {
                Layout.fillWidth: true
                text: root.title
                color: Theme.textStrong
                font.pixelSize: Theme.fontTitle
                font.weight: Theme.fontWeightSemiBold
                elide: Text.ElideRight
            }

            D.ToolButton {
                visible: root.collapsible
                implicitWidth: 24
                implicitHeight: 24
                flat: true
                contentItem: QQC2.Label {
                    text: root.expanded ? "▾" : "▸"
                    color: Theme.textSecondary
                    font.pixelSize: Theme.fontBody
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
                onClicked: root.expanded = !root.expanded
            }
        }

        // Body.
        GridLayout {
            id: body
            columns: 1
            columnSpacing: 0
            rowSpacing: Theme.cardInnerGap
            Layout.fillWidth: true
            Layout.minimumWidth: 0
            visible: root.expanded
        }
    }
}
