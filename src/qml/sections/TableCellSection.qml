import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import "../components"
import A11yInspector 1.0

// TableCell interface: position/span, header cells and owning table,
// all jumpable.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Table Cell")
    visible: inspector && inspector.tableCell.available

    signal revealRequested(var handle)

    component HeaderList: ColumnLayout {
        id: list
        property string heading: ""
        property var items: []
        Layout.fillWidth: true
        spacing: 2

        QQC2.Label {
            text: list.heading
            color: Theme.textSecondary
            font.pixelSize: Theme.fontLabel
            font.weight: Theme.fontWeightMedium
            Layout.fillWidth: true
            Layout.topMargin: Theme.spacingXs
        }

        Repeater {
            model: list.items
            delegate: RowLayout {
                required property var modelData
                Layout.fillWidth: true
                spacing: Theme.spacingXs
                QQC2.Label {
                    text: modelData.name
                    color: Theme.textPrimary
                    font.pixelSize: Theme.fontCaption
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
                D.ToolButton {
                    implicitWidth: 24
                    implicitHeight: 24
                    flat: true
                    contentItem: QQC2.Label {
                        text: "↗"
                        color: Theme.textSecondary
                        font.pixelSize: Theme.fontBody
                        horizontalAlignment: Text.AlignHCenter
                        verticalAlignment: Text.AlignVCenter
                    }
                    onClicked: box.revealRequested(modelData.handle)
                }
            }
        }

        QQC2.Label {
            visible: list.items.length === 0
            text: qsTr("(none)")
            color: Theme.textMuted
            font.pixelSize: Theme.fontCaption
            Layout.fillWidth: true
        }
    }

    KVRow { k: qsTr("Position"); v: inspector ? qsTr("row %1, column %2").arg(inspector.tableCell.row).arg(inspector.tableCell.column) : "" }
    KVRow { k: qsTr("Row span"); v: inspector ? inspector.tableCell.rowSpan : "" }
    KVRow { k: qsTr("Column span"); v: inspector ? inspector.tableCell.columnSpan : "" }

    RowLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingSm
        visible: inspector && inspector.tableCell.available

        QQC2.Label {
            text: qsTr("Table")
            color: Theme.textSecondary
            font.pixelSize: Theme.fontLabel
            Layout.preferredWidth: 120
        }
        D.Button {
            text: qsTr("Jump to table")
            onClicked: box.revealRequested(inspector.tableCell.tableInfo().handle)
        }
    }

    HeaderList { heading: qsTr("Row headers"); items: inspector ? inspector.tableCell.rowHeaders : [] }
    HeaderList { heading: qsTr("Column headers"); items: inspector ? inspector.tableCell.columnHeaders : [] }
}
