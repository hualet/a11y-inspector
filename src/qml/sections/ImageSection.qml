import QtQuick
import QtQuick.Layouts
import "../components"
import A11yInspector 1.0

// Image interface: description, locale, screen extents.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Image")
    visible: inspector && inspector.image.available

    KVRow { k: qsTr("Description"); v: inspector ? inspector.image.description : ""; wrap: true }
    KVRow { k: qsTr("Locale"); v: inspector ? inspector.image.locale : "" }
    KVRow {
        k: qsTr("Extents (screen)")
        v: inspector
            ? qsTr("x=%1 y=%2 %3×%4")
                .arg(inspector.image.extents.x).arg(inspector.image.extents.y)
                .arg(inspector.image.extents.width).arg(inspector.image.extents.height)
            : ""
        valueFontFamily: Theme.fontMono
    }
}
