import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import "../components"
import A11yInspector 1.0

// EditableText interface: write access to the text content. Mutations show up
// live in the Text section via text-changed events.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Editable Text")
    visible: inspector && inspector.editableText.available

    // Insert at caret.
    RowLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingSm

        QQC2.Label {
            text: qsTr("Insert at caret")
            color: Theme.textSecondary
            font.pixelSize: Theme.fontLabel
            Layout.preferredWidth: 120
        }

        D.LineEdit {
            id: insertEdit
            Layout.fillWidth: true
            placeholderText: qsTr("text to insert")
        }
        D.Button {
            text: qsTr("Insert")
            enabled: insertEdit.text.length > 0
            onClicked: {
                inspector.editableText.insertText(inspector.text.caretOffset, insertEdit.text)
                insertEdit.clear()
            }
        }
    }

    // Delete a range.
    RowLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingSm

        QQC2.Label {
            text: qsTr("Delete range")
            color: Theme.textSecondary
            font.pixelSize: Theme.fontLabel
            Layout.preferredWidth: 120
        }

        D.SpinBox {
            id: delStart
            from: 0
            to: inspector ? inspector.text.characterCount : 0
            editable: true
        }
        QQC2.Label {
            text: "–"
            color: Theme.textMuted
        }
        D.SpinBox {
            id: delEnd
            from: 0
            to: inspector ? inspector.text.characterCount : 0
            editable: true
        }
        D.Button {
            text: qsTr("Delete")
            enabled: delEnd.value > delStart.value
            onClicked: inspector.editableText.deleteText(delStart.value, delEnd.value)
        }
    }

    // Replace all contents.
    RowLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingSm

        QQC2.Label {
            text: qsTr("Set contents")
            color: Theme.textSecondary
            font.pixelSize: Theme.fontLabel
            Layout.preferredWidth: 120
        }

        D.LineEdit {
            id: setEdit
            Layout.fillWidth: true
            placeholderText: qsTr("replace all text")
        }
        D.WarningButton {
            text: qsTr("Replace")
            enabled: setEdit.text.length > 0
            onClicked: {
                inspector.editableText.setText(setEdit.text)
                setEdit.clear()
            }
        }
    }
}
