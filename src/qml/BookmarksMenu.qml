import QtQuick
import QtQuick.Controls as QQC2
import org.deepin.dtk 1.0 as D
import A11yInspector 1.0

// Title-bar submenu listing persisted bookmarks. Jump resolution happens in
// BookmarkStore; the actual tree reveal is delegated to the main window via
// jumpRequested.
D.Menu {
    id: root

    title: qsTr("Bookmarks")

    signal jumpRequested(var handle)
    signal manageRequested()

    Instantiator {
        id: bookmarkItems
        model: _bookmarks
        delegate: D.MenuItem {
            text: "%1 — %2".arg(model.label).arg(model.appName)
            onTriggered: root.jumpRequested(_bookmarks.resolve(model.index))
        }
        onObjectAdded: (index, object) => root.insertItem(index, object)
        onObjectRemoved: (index, object) => root.removeItem(object)
    }

    D.MenuItem {
        text: qsTr("No bookmarks")
        enabled: false
        visible: bookmarkItems.count === 0
    }

    D.MenuSeparator {}

    D.MenuItem {
        text: qsTr("Manage Bookmarks…")
        onTriggered: root.manageRequested()
    }
}
