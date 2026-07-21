import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Component interface: screen extents, layer, alpha.
GroupBox {
    id: box
    property var inspector: null
    title: qsTr("Component")
    visible: inspector && inspector.hasComponent
    Layout.fillWidth: true

    ColumnLayout {
        width: box.availableWidth
        spacing: 2

        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("Extents"); color: palette.placeholderText; Layout.preferredWidth: 110 }
            Label {
                text: inspector
                      ? qsTr("x=%1 y=%2 %3×%4").arg(inspector.extents.x)
                          .arg(inspector.extents.y).arg(inspector.extents.width)
                          .arg(inspector.extents.height)
                      : ""
            }
        }
        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("Layer"); color: palette.placeholderText; Layout.preferredWidth: 110 }
            Label { text: inspector ? inspector.layerName : "" }
        }
        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("Alpha"); color: palette.placeholderText; Layout.preferredWidth: 110 }
            Label { text: inspector ? inspector.alpha : "" }
        }
    }
}
