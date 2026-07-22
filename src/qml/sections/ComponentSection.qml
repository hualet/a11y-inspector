import QtQuick
import QtQuick.Layouts
import "../components"
import A11yInspector 1.0

// Component interface: extents in screen/window/parent coords, layer, alpha,
// MDI z-order.
SectionCard {
    id: box
    property var inspector: null
    title: qsTr("Component")
    visible: inspector && inspector.component.available

    function fmtRect(r) {
        return qsTr("x=%1 y=%2 %3×%4").arg(r.x).arg(r.y).arg(r.width).arg(r.height)
    }

    KVRow { k: qsTr("Extents (screen)"); v: inspector ? box.fmtRect(inspector.component.extents) : ""; valueFontFamily: Theme.fontMono }
    KVRow { k: qsTr("Extents (window)"); v: inspector ? box.fmtRect(inspector.component.extentsWindow) : ""; valueFontFamily: Theme.fontMono }
    KVRow { k: qsTr("Extents (parent)"); v: inspector ? box.fmtRect(inspector.component.extentsParent) : ""; valueFontFamily: Theme.fontMono }
    KVRow { k: qsTr("Layer"); v: inspector ? inspector.component.layerName : "" }
    KVRow { k: qsTr("MDI z-order"); v: inspector ? inspector.component.zOrder : "" }
    KVRow { k: qsTr("Alpha"); v: inspector ? inspector.component.alpha : "" }
}
