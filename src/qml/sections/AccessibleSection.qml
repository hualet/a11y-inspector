import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import "../components"
import A11yInspector 1.0

// Accessible interface: name/description/role/states/attributes/relations.
// Always present when an accessible is selected.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Accessible")
    visible: inspector && inspector.hasAccessible

    signal revealRequested(var handle)

    KVRow { k: qsTr("Name"); v: inspector ? inspector.accessible.name : "" }
    KVRow { k: qsTr("Role"); v: inspector ? inspector.accessible.roleName : "" }
    KVRow { k: qsTr("Localized role"); v: inspector ? inspector.accessible.localizedRoleName : "" }
    KVRow { k: qsTr("Description"); v: inspector ? inspector.accessible.description : ""; wrap: true }
    KVRow { k: qsTr("Help text"); v: inspector ? inspector.accessible.helpText : ""; wrap: true }
    KVRow { k: qsTr("Locale"); v: inspector ? inspector.accessible.locale : "" }
    KVRow { k: qsTr("Accessible ID"); v: inspector ? inspector.accessible.accessibleId : ""; valueFontFamily: Theme.fontMono }
    KVRow { k: qsTr("Process ID"); v: inspector ? inspector.accessible.processId : "" }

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
            model: inspector ? inspector.accessible.states : []
            StateChip {
                text: modelData
                background: Theme.infoSoft
                foreground: Theme.info
            }
        }
    }

    QQC2.Label {
        visible: inspector && inspector.accessible.states.length === 0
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
            model: inspector ? inspector.accessible.attributes : []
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
        visible: inspector && inspector.accessible.attributes.length === 0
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
            model: inspector ? inspector.accessible.relations : []
            delegate: ColumnLayout {
                id: relDelegate
                required property var modelData
                Layout.fillWidth: true
                spacing: 2

                Repeater {
                    model: relDelegate.modelData.targets
                    delegate: RowLayout {
                        required property var modelData
                        Layout.fillWidth: true
                        spacing: Theme.spacingXs

                        QQC2.Label {
                            text: relDelegate.modelData.type + " → " + modelData.name
                            Layout.fillWidth: true
                            color: Theme.textPrimary
                            font.pixelSize: Theme.fontCaption
                            elide: Text.ElideRight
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
            }
        }
    }

    QQC2.Label {
        visible: inspector && inspector.accessible.relations.length === 0
        text: qsTr("(no relations)")
        color: Theme.textMuted
        font.pixelSize: Theme.fontCaption
        Layout.fillWidth: true
    }
}
