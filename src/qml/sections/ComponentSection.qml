import QtQuick
import QtQuick.Layouts
import "../components"
import A11yInspector 1.0

// Component interface: screen extents, layer, alpha.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Component")
    visible: inspector && inspector.hasComponent

    KVRow {
        k: qsTr("Extents")
        v: inspector
            ? qsTr("x=%1 y=%2 %3×%4")
                .arg(inspector.extents.x).arg(inspector.extents.y)
                .arg(inspector.extents.width).arg(inspector.extents.height)
            : ""
        valueFontFamily: Theme.fontMono
    }
    KVRow { k: qsTr("Layer"); v: inspector ? inspector.layerName : "" }
    KVRow { k: qsTr("Alpha"); v: inspector ? inspector.alpha : "" }
}
