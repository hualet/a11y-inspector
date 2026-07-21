import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import "../components"
import A11yInspector 1.0

// Text interface: read-only content, caret, per-offset attributes. Selecting
// text (or an attribute run) flashes its range extents on screen.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Text")
    visible: inspector && inspector.text.available

    signal highlightRange(int start, int end)

    // Result of the last attributesAt query: {start, end, attributes}.
    property var attrInfo: null

    function queryAttributes(offset) {
        if (inspector && inspector.text.available)
            attrInfo = inspector.text.attributesAt(offset)
        else
            attrInfo = null
        if (attrInfo && attrInfo.end > attrInfo.start)
            contentArea.select(attrInfo.start, attrInfo.end)
        else
            contentArea.deselect()
    }

    onVisibleChanged: if (!visible) attrInfo = null

    KVRow { k: qsTr("Character count"); v: inspector ? inspector.text.characterCount : "" }
    KVRow { k: qsTr("Caret offset"); v: inspector ? inspector.text.caretOffset : "" }

    // Per-offset text attributes.
    RowLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingSm

        QQC2.Label {
            text: qsTr("Attributes at")
            color: Theme.textSecondary
            font.pixelSize: Theme.fontLabel
            Layout.preferredWidth: 120
        }

        D.SpinBox {
            id: offsetSpin
            from: 0
            to: inspector ? Math.max(0, inspector.text.characterCount - 1) : 0
            editable: true
            onValueModified: box.queryAttributes(value)
        }

        QQC2.Label {
            visible: box.attrInfo && box.attrInfo.end > box.attrInfo.start
            text: box.attrInfo ? qsTr("run %1–%2").arg(box.attrInfo.start).arg(box.attrInfo.end) : ""
            color: Theme.textMuted
            font.pixelSize: Theme.fontCaption
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 2
        visible: box.attrInfo && box.attrInfo.attributes.length > 0
        Repeater {
            model: box.attrInfo ? box.attrInfo.attributes : []
            QQC2.Label {
                Layout.fillWidth: true
                text: modelData
                color: Theme.textPrimary
                font.pixelSize: Theme.fontCaption
                font.family: Theme.fontMono
                elide: Text.ElideRight
            }
        }
    }

    QQC2.Label {
        visible: box.attrInfo && box.attrInfo.attributes.length === 0
        text: qsTr("(no attributes)")
        color: Theme.textMuted
        font.pixelSize: Theme.fontCaption
        Layout.fillWidth: true
    }

    QQC2.Label {
        text: qsTr("Content")
        color: Theme.textSecondary
        font.pixelSize: Theme.fontLabel
        font.weight: Theme.fontWeightMedium
        Layout.fillWidth: true
        Layout.topMargin: Theme.spacingXs
    }

    Rectangle {
        Layout.fillWidth: true
        Layout.preferredHeight: 140
        radius: Theme.radiusSm
        color: Theme.codeBg
        border.width: 1
        border.color: Theme.border

        QQC2.ScrollView {
            anchors.fill: parent
            anchors.margins: 8
            clip: true

            D.TextArea {
                id: contentArea
                readOnly: true
                text: inspector ? inspector.text.text : ""
                color: Theme.textPrimary
                font.pixelSize: Theme.fontCaption
                font.family: Theme.fontMono
                wrapMode: QQC2.TextArea.Wrap
                background: null
                onSelectionEndChanged: {
                    if (selectionEnd > selectionStart)
                        box.highlightRange(selectionStart, selectionEnd)
                }
            }
        }
    }
}
