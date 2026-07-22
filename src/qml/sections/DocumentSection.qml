import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import "../components"
import A11yInspector 1.0

// Document interface: locale and document attributes.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Document")
    visible: inspector && inspector.document.available

    KVRow { k: qsTr("Locale"); v: inspector ? inspector.document.locale : "" }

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
            model: inspector ? inspector.document.attributes : []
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
        visible: inspector && inspector.document.attributes.length === 0
        text: qsTr("(no attributes)")
        color: Theme.textMuted
        font.pixelSize: Theme.fontCaption
        Layout.fillWidth: true
    }
}
