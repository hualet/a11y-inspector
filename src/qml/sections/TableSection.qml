import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import "../components"
import A11yInspector 1.0

// Table interface: dimensions, selection counts, caption/summary and
// per-row/column header lookup with jump.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Table")
    visible: inspector && inspector.table.available

    signal revealRequested(var handle)

    // Result of the last headerInfo query: {rowName, rowHandle, columnName, columnHandle}.
    property var headerInfo: null

    function queryHeaders() {
        if (inspector && inspector.table.available)
            headerInfo = inspector.table.headerInfo(rowSpin.value, colSpin.value)
        else
            headerInfo = null
    }

    onVisibleChanged: if (!visible) headerInfo = null

    KVRow { k: qsTr("Rows"); v: inspector ? inspector.table.rowCount : "" }
    KVRow { k: qsTr("Columns"); v: inspector ? inspector.table.columnCount : "" }
    KVRow { k: qsTr("Selected rows"); v: inspector ? inspector.table.selectedRowCount : "" }
    KVRow { k: qsTr("Selected columns"); v: inspector ? inspector.table.selectedColumnCount : "" }
    KVRow { k: qsTr("Caption"); v: inspector ? inspector.table.captionName : "" }
    KVRow { k: qsTr("Summary"); v: inspector ? inspector.table.summaryName : "" }

    RowLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingSm

        QQC2.Label {
            text: qsTr("Header at")
            color: Theme.textSecondary
            font.pixelSize: Theme.fontLabel
            Layout.preferredWidth: 120
        }

        D.SpinBox {
            id: rowSpin
            from: 0
            to: inspector ? Math.max(0, inspector.table.rowCount - 1) : 0
            editable: true
            onValueModified: box.queryHeaders()
        }
        D.SpinBox {
            id: colSpin
            from: 0
            to: inspector ? Math.max(0, inspector.table.columnCount - 1) : 0
            editable: true
            onValueModified: box.queryHeaders()
        }
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingXs
        visible: box.headerInfo && box.headerInfo.rowName !== undefined

        QQC2.Label {
            text: qsTr("Row header: %1").arg(box.headerInfo ? box.headerInfo.rowName : "")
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
            onClicked: box.revealRequested(box.headerInfo.rowHandle)
        }
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingXs
        visible: box.headerInfo && box.headerInfo.columnName !== undefined

        QQC2.Label {
            text: qsTr("Column header: %1").arg(box.headerInfo ? box.headerInfo.columnName : "")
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
            onClicked: box.revealRequested(box.headerInfo.columnHandle)
        }
    }
}
