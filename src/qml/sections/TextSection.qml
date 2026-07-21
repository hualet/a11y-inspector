import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Text interface: read-only text content, length and caret.
GroupBox {
    id: box
    property var inspector: null
    title: qsTr("Text")
    visible: inspector && inspector.hasText
    Layout.fillWidth: true

    ColumnLayout {
        width: box.availableWidth
        spacing: 2

        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("Character count"); color: palette.placeholderText; Layout.preferredWidth: 130 }
            Label { text: inspector ? inspector.characterCount : "" }
        }
        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("Caret offset"); color: palette.placeholderText; Layout.preferredWidth: 130 }
            Label { text: inspector ? inspector.caretOffset : "" }
        }
        ScrollView {
            Layout.fillWidth: true
            Layout.preferredHeight: 120
            clip: true
            TextArea {
                readOnly: true
                text: inspector ? inspector.text : ""
                wrapMode: TextArea.Wrap
                background: Rectangle { color: palette.alternateBase; radius: 3 }
            }
        }
    }
}
