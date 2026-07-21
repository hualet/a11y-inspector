import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import "../components"
import A11yInspector 1.0

// Accessible interface: name/description/role/states/attributes/relations.
// Always present when an accessible is selected.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Accessible")
    visible: inspector && inspector.hasAccessible

    KVRow { k: qsTr("Name"); v: inspector ? inspector.name : "" }
    KVRow { k: qsTr("Role"); v: inspector ? inspector.roleName : "" }
    KVRow { k: qsTr("Localized role"); v: inspector ? inspector.localizedRoleName : "" }
    KVRow { k: qsTr("Description"); v: inspector ? inspector.description : ""; wrap: true }
    KVRow { k: qsTr("Help text"); v: inspector ? inspector.helpText : ""; wrap: true }
    KVRow { k: qsTr("Locale"); v: inspector ? inspector.locale : "" }
    KVRow { k: qsTr("Accessible ID"); v: inspector ? inspector.accessibleId : ""; valueFontFamily: Theme.fontMono }
    KVRow { k: qsTr("Process ID"); v: inspector ? inspector.processId : "" }

    QQC2.Label {
        text: qsTr("States")
        color: Theme.textSecondary
        font.pixelSize: Theme.fontLabel
        font.weight: Theme.fontWeightMedium
        Layout.fillWidth: true
        Layout.topMargin: Theme.spacingXs
    }

    Flow {
        Layout.fillWidth: true
        spacing: Theme.spacingXs
        Repeater {
            model: inspector ? inspector.states : []
            StateChip {
                text: modelData
                background: Theme.infoSoft
                foreground: Theme.info
            }
        }
    }

    QQC2.Label {
        visible: inspector && inspector.states.length === 0
        text: qsTr("(no states)")
        color: Theme.textMuted
        font.pixelSize: Theme.fontCaption
        Layout.fillWidth: true
    }

    QQC2.Label {
        text: qsTr("Attributes")
        color: Theme.textSecondary
        font.pixelSize: Theme.fontLabel
        font.weight: Theme.fontWeightMedium
        Layout.fillWidth: true
        Layout.topMargin: Theme.spacingXs
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 2
        Repeater {
            model: inspector ? inspector.attributes : []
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
        visible: inspector && inspector.attributes.length === 0
        text: qsTr("(no attributes)")
        color: Theme.textMuted
        font.pixelSize: Theme.fontCaption
        Layout.fillWidth: true
    }

    QQC2.Label {
        text: qsTr("Relations")
        color: Theme.textSecondary
        font.pixelSize: Theme.fontLabel
        font.weight: Theme.fontWeightMedium
        Layout.fillWidth: true
        Layout.topMargin: Theme.spacingXs
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 2
        Repeater {
            model: inspector ? inspector.relations : []
            QQC2.Label {
                text: modelData.type + " → " + (modelData.targets || []).join(", ")
                Layout.fillWidth: true
                color: Theme.textPrimary
                font.pixelSize: Theme.fontCaption
                elide: Text.ElideRight
            }
        }
    }

    QQC2.Label {
        visible: inspector && inspector.relations.length === 0
        text: qsTr("(no relations)")
        color: Theme.textMuted
        font.pixelSize: Theme.fontCaption
        Layout.fillWidth: true
    }
}
