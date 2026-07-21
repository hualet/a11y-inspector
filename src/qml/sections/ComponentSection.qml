import QtQuick
import QtQuick.Layouts
import "../components"
import A11yInspector 1.0

// Component interface: screen extents, layer, alpha.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Component")
    visible: inspector && inspector.component.available

    KVRow {
        k: qsTr("Extents")
        v: inspector
            ? qsTr("x=%1 y=%2 %3×%4")
                .arg(inspector.component.extents.x).arg(inspector.component.extents.y)
                .arg(inspector.component.extents.width).arg(inspector.component.extents.height)
            : ""
        valueFontFamily: Theme.fontMono
    }
    KVRow { k: qsTr("Layer"); v: inspector ? inspector.component.layerName : "" }
    KVRow { k: qsTr("Alpha"); v: inspector ? inspector.component.alpha : "" }
}
