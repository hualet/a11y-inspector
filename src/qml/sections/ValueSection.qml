import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import "../components"
import A11yInspector 1.0

// Value interface: current/min/max/minIncrement with a live editable spinbox.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Value")
    visible: inspector && inspector.value.available

    signal setValue(real v)

    KVRow { k: qsTr("Minimum"); v: inspector ? inspector.value.minimumValue.toFixed(3) : ""; valueFontFamily: Theme.fontMono }
    KVRow { k: qsTr("Maximum"); v: inspector ? inspector.value.maximumValue.toFixed(3) : ""; valueFontFamily: Theme.fontMono }
    KVRow { k: qsTr("Min increment"); v: inspector ? inspector.value.minimumIncrement.toFixed(3) : ""; valueFontFamily: Theme.fontMono }

    RowLayout {
        Layout.fillWidth: true
        spacing: Theme.spacingSm

        QQC2.Label {
            text: qsTr("Current")
            color: Theme.textSecondary
            font.pixelSize: Theme.fontLabel
            Layout.preferredWidth: 120
        }

        D.SpinBox {
            id: spin
            // Scale doubles to int for SpinBox (3 decimal places).
            readonly property real factor: 1000.0
            from: inspector ? Math.round(inspector.value.minimumValue * factor) : 0
            to: inspector ? Math.round(inspector.value.maximumValue * factor) : 0
            value: inspector ? Math.round(inspector.value.currentValue * factor) : 0
            stepSize: inspector && inspector.value.minimumIncrement > 0
                      ? Math.max(1, Math.round(inspector.value.minimumIncrement * factor)) : 1
            onValueModified: box.setValue(value / factor)
            editable: true
        }
    }
}
