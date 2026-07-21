import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

// Application interface: toolkit/version/atspi version/id.
GroupBox {
    id: box
    property var inspector: null
    title: qsTr("Application")
    visible: inspector && inspector.isApplication
    Layout.fillWidth: true

    ColumnLayout {
        width: box.availableWidth
        spacing: 2

        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("Toolkit"); color: palette.placeholderText; Layout.preferredWidth: 130 }
            Label { text: inspector ? inspector.toolkitName : "" }
        }
        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("Toolkit version"); color: palette.placeholderText; Layout.preferredWidth: 130 }
            Label { text: inspector ? inspector.toolkitVersion : "" }
        }
        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("AT-SPI version"); color: palette.placeholderText; Layout.preferredWidth: 130 }
            Label { text: inspector ? inspector.atspiVersion : "" }
        }
        RowLayout { Layout.fillWidth: true
            Label { text: qsTr("App ID"); color: palette.placeholderText; Layout.preferredWidth: 130 }
            Label { text: inspector ? inspector.appId : "" }
        }
    }
}
