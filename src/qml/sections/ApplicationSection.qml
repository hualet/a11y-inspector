import QtQuick
import QtQuick.Layouts
import "../components"
import A11yInspector 1.0

// Application interface: toolkit/version/atspi version/id.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Application")
    visible: inspector && inspector.application.available

    KVRow { k: qsTr("Toolkit"); v: inspector ? inspector.application.toolkitName : "" }
    KVRow { k: qsTr("Toolkit version"); v: inspector ? inspector.application.toolkitVersion : "" }
    KVRow { k: qsTr("AT-SPI version"); v: inspector ? inspector.application.atspiVersion : "" }
    KVRow { k: qsTr("App ID"); v: inspector ? inspector.application.appId : ""; valueFontFamily: Theme.fontMono }
}
