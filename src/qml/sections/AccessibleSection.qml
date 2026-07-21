import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Accessible interface: name/description/role/states/attributes/relations.
// Always present when an accessible is selected.
GroupBox {
    id: box
    property var inspector: null
    title: qsTr("Accessible")
    visible: inspector && inspector.hasAccessible
    Layout.fillWidth: true

    ColumnLayout {
        width: box.availableWidth
        spacing: 2

        KVRow { k: qsTr("Name"); v: inspector ? inspector.name : "" }
        KVRow { k: qsTr("Role"); v: inspector ? inspector.roleName : "" }
        KVRow { k: qsTr("Localized role"); v: inspector ? inspector.localizedRoleName : "" }
        KVRow { k: qsTr("Description"); v: inspector ? inspector.description : ""; wrap: true }
        KVRow { k: qsTr("Help text"); v: inspector ? inspector.helpText : ""; wrap: true }
        KVRow { k: qsTr("Locale"); v: inspector ? inspector.locale : "" }
        KVRow { k: qsTr("Accessible ID"); v: inspector ? inspector.accessibleId : "" }
        KVRow { k: qsTr("Process ID"); v: inspector ? inspector.processId : "" }

        Label { text: qsTr("States"); font.bold: true; Layout.topMargin: 6 }
        Flow {
            Layout.fillWidth: true
            spacing: 4
            Repeater {
                model: inspector ? inspector.states : []
                Rectangle {
                    color: palette.alternateBase
                    radius: 3
                    width: stateLbl.implicitWidth + 10
                    height: stateLbl.implicitHeight + 4
                    Label { id: stateLbl; anchors.centerIn: parent; text: modelData }
                }
            }
        }

        Label { text: qsTr("Attributes"); font.bold: true; Layout.topMargin: 6 }
        Repeater {
            model: inspector ? inspector.attributes : []
            Label {
                Layout.fillWidth: true
                text: modelData
                font.family: "monospace"
                elide: Text.ElideRight
            }
        }

        Label { text: qsTr("Relations"); font.bold: true; Layout.topMargin: 6 }
        Repeater {
            model: inspector ? inspector.relations : []
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 0
                Label {
                    text: modelData.type + " → " + (modelData.targets || []).join(", ")
                    Layout.fillWidth: true
                    elide: Text.ElideRight
                }
            }
        }
    }

    component KVRow : RowLayout {
        property string k: ""
        property string v: ""
        property bool wrap: false
        Layout.fillWidth: true
        Label { text: k; color: palette.placeholderText; Layout.preferredWidth: 110 }
        Label {
            text: v
            Layout.fillWidth: true
            wrapMode: wrap ? Text.WordWrap : Text.ElideRight
            elide: wrap ? Text.ElideNone : Text.ElideRight
        }
    }
}
