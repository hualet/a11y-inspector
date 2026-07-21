import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Value interface: current/min/max/minIncrement with a live editable spinbox.
GroupBox {
    id: box
    property var inspector: null
    title: qsTr("Value")
    visible: inspector && inspector.hasValue
    Layout.fillWidth: true

    signal setValue(real v)

    ColumnLayout {
        width: box.availableWidth
        spacing: 4

        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("Minimum"); color: palette.placeholderText; Layout.preferredWidth: 130 }
            Label { text: inspector ? inspector.minimumValue.toFixed(3) : "" }
        }
        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("Maximum"); color: palette.placeholderText; Layout.preferredWidth: 130 }
            Label { text: inspector ? inspector.maximumValue.toFixed(3) : "" }
        }
        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("Min increment"); color: palette.placeholderText; Layout.preferredWidth: 130 }
            Label { text: inspector ? inspector.minimumIncrement.toFixed(3) : "" }
        }
        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("Current"); color: palette.placeholderText; Layout.preferredWidth: 130 }
            SpinBox {
                id: spin
                // Scale doubles to int for SpinBox (3 decimal places).
                readonly property real factor: 1000.0
                from: inspector ? Math.round(inspector.minimumValue * factor) : 0
                to: inspector ? Math.round(inspector.maximumValue * factor) : 0
                value: inspector ? Math.round(inspector.currentValue * factor) : 0
                stepSize: inspector && inspector.minimumIncrement > 0
                          ? Math.max(1, Math.round(inspector.minimumIncrement * factor)) : 1
                onValueModified: box.setValue(value / factor)
                editable: true
            }
        }
    }
}
