pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import A11yInspector 1.0

D.ApplicationWindow {
    id: window

    visible: true
    width: 1280
    height: 820
    minimumWidth: 960
    minimumHeight: 640
    title: qsTr("a11y-inspector")
    color: "transparent"
    flags: Qt.Window | Qt.WindowTitleHint | Qt.WindowMinimizeButtonHint
           | Qt.WindowMaximizeButtonHint | Qt.WindowCloseButtonHint

    D.DWindow.enabled: true

    readonly property int sidebarWidth: 360

    function showToast(message) {
        D.DTK.sendMessage(window, String(message), "", 3000,
                          "a11y-toast-" + (++window.toastSerial))
    }

    property int toastSerial: 0

    header: D.TitleBar {
        id: mainHeader

        enableInWindowBlendBlur: true

        Item {
            anchors.fill: parent
            z: -1

            // The sidebar divider continues through the header.
            Rectangle {
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                width: 1
                x: window.sidebarWidth - 1
                color: Theme.divider
            }
        }

        QQC2.Label {
            anchors.left: parent.left
            anchors.leftMargin: 14
            anchors.verticalCenter: parent.verticalCenter
            text: qsTr("a11y-inspector")
            color: Theme.textStrong
            font.pixelSize: Theme.fontBody
            font.weight: Theme.fontWeightMedium
        }

        menu: D.Menu {
            D.ThemeMenu {}
            D.MenuSeparator {}
            D.MenuItem {
                text: qsTr("Refresh Registry")
                onTriggered: _treeModel.refresh()
            }
            D.MenuItem {
                text: qsTr("Refresh Node")
                onTriggered: treePanel.refreshCurrent()
            }
            D.MenuSeparator {}
            D.AboutAction { aboutDialog: aboutDialogComponent }
            D.QuitAction {}
        }

        D.WindowButtonGroup {
            anchors.top: parent.top
            anchors.right: parent.right
        }
    }

    // Created lazily by the About action on first use.
    Component {
        id: aboutDialogComponent

        D.AboutDialog {
            transientParent: window
            modality: Qt.NonModal
            windowTitle: qsTr("About a11y-inspector")
            productName: qsTr("a11y-inspector")
            description: qsTr("Inspect the AT-SPI accessibility tree on deepin/DDE. Built with Qt6, DTK6 and libatspi.")
            websiteName: qsTr("GitHub")
            websiteLink: "https://github.com/hualet/a11y-inspector"
            license: "GPLv3"
        }
    }

    // Body: sidebar (tree) | content (interface inspector). The header is
    // overlaid above this via D.DWindow, so the top inset clears it.
    Item {
        anchors.fill: parent
        anchors.topMargin: -mainHeader.height

        // Sidebar surface.
        Item {
            id: sidebarShell
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: window.sidebarWidth

            D.StyledBehindWindowBlur {
                control: sidebarShell
                anchors.fill: parent
                cornerRadius: 0
                blendColor: valid ? Theme.sidebarBlurBlend : Theme.sidebarBlurFallback
            }

            Rectangle {
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                anchors.right: parent.right
                width: 1
                color: Theme.divider
            }

            TreePanel {
                id: treePanel
                anchors.fill: parent
                anchors.topMargin: mainHeader.height
                model: _treeModel
                onSelected: (handle) => {
                    _inspector.setAccessible(handle)
                    if (_inspector.component.available)
                        _highlighter.highlight(_inspector.screenExtents())
                }
            }
        }

        // Content surface.
        Rectangle {
            id: contentBase
            anchors.left: sidebarShell.right
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            color: Theme.bg

            InterfacePanel {
                id: interfacePanel
                anchors.fill: parent
                anchors.topMargin: mainHeader.height
                inspector: _inspector
                onHighlightRequested: {
                    if (_inspector.component.available)
                        _highlighter.highlight(_inspector.screenExtents())
                }
                onHighlightRange: (s, e) => {
                    const r = _inspector.text.rangeExtents(s, e)
                    if (r.width > 0 && r.height > 0)
                        _highlighter.highlight(r)
                }
                onRevealRequested: (h) => treePanel.reveal(h)
                onInvokeAction: (idx) => _inspector.action.invoke(idx)
                onSetValue: (v) => _inspector.value.setValue(v)
                onSelectChild: (i) => _inspector.selection.selectChild(i)
                onDeselectChild: (i) => _inspector.selection.deselectChild(i)
                onSelectAll: _inspector.selection.selectAll()
                onClearSelection: _inspector.selection.clearSelection()
            }
        }
    }

    // Status bar.
    footer: Rectangle {
        height: 28
        color: Theme.bg

        Rectangle {
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 1
            color: Theme.divider
        }

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 14
            anchors.rightMargin: 14
            spacing: Theme.spacingMd

            QQC2.Label {
                text: _inspector.hasAccessible
                      ? qsTr("%1 — %2").arg(_inspector.accessible.name).arg(_inspector.accessible.roleName)
                      : qsTr("No selection")
                color: Theme.textSecondary
                font.pixelSize: Theme.fontLabel
                elide: Text.ElideRight
                Layout.fillWidth: true
            }

            QQC2.Label {
                visible: _inspector.hasAccessible && _inspector.indexPath.length > 0
                text: qsTr("Path: %1").arg(_inspector.indexPath)
                color: Theme.textMuted
                font.pixelSize: Theme.fontCaption
                font.family: Theme.fontMono
            }

            Rectangle {
                radius: 4
                implicitWidth: statusDot.implicitWidth + 14
                implicitHeight: 16
                color: _bridge ? Theme.successSoft : Theme.neutralSoft
                QQC2.Label {
                    id: statusDot
                    anchors.centerIn: parent
                    text: _bridge ? qsTr("AT-SPI ready") : qsTr("AT-SPI unavailable")
                    color: _bridge ? Theme.success : Theme.textSecondary
                    font.pixelSize: Theme.fontCaption
                }
            }
        }
    }
}
