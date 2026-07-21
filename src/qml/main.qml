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
    D.DWindow.themeType: Theme.dark ? D.ApplicationHelper.DarkType : D.ApplicationHelper.LightType

    readonly property int sidebarWidth: 360

    function showToast(message) {
        D.DTK.sendMessage(window, String(message), "", 3000,
                          "a11y-toast-" + (++window.toastSerial))
    }

    property int toastSerial: 0

    header: D.TitleBar {
        id: mainHeader

        Item {
            anchors.fill: parent
            z: -1

            Item {
                id: headerSidebarSurface
                anchors.left: parent.left
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                width: window.sidebarWidth

                Rectangle {
                    anchors.top: parent.top
                    anchors.bottom: parent.bottom
                    anchors.right: parent.right
                    width: 1
                    color: Theme.divider
                }
            }

            Rectangle {
                id: headerContentSurface
                anchors.left: headerSidebarSurface.right
                anchors.top: parent.top
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                color: Theme.bg

                D.StyledBehindWindowBlur {
                    control: headerContentSurface
                    anchors.fill: parent
                    cornerRadius: 0
                    blendColor: valid
                                ? Qt.rgba(Theme.bg.r, Theme.bg.g, Theme.bg.b,
                                          Theme.headerOverlayOpacity)
                                : Theme.headerBlurFallback
                }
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
            D.MenuItem {
                text: qsTr("跟随系统主题")
                onTriggered: Theme.mode = "system"
            }
            D.MenuItem {
                text: qsTr("浅色主题")
                onTriggered: Theme.mode = "light"
            }
            D.MenuItem {
                text: qsTr("深色主题")
                onTriggered: Theme.mode = "dark"
            }

            D.MenuSeparator {}

            D.MenuItem {
                text: qsTr("关于")
                onTriggered: aboutDialog.visible = true
            }

            D.MenuItem {
                text: qsTr("退出")
                onTriggered: Qt.quit()
            }
        }

        D.WindowButtonGroup {
            anchors.top: parent.top
            anchors.right: parent.right
        }
    }

    D.AboutDialog {
        id: aboutDialog

        visible: false
        transientParent: window
        modality: Qt.WindowModal
        windowTitle: qsTr("About a11y-inspector")
        productName: qsTr("a11y-inspector")
        version: Qt.application.version
        description: qsTr("Inspect the AT-SPI accessibility tree on deepin/DDE. Built with Qt6, DTK6 and libatspi.")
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
                    if (_inspector.hasComponent)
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
                    if (_inspector.hasComponent)
                        _highlighter.highlight(_inspector.screenExtents())
                }
                onInvokeAction: (idx) => _inspector.invokeAction(idx)
                onSetValue: (v) => _inspector.setValue(v)
                onSelectChild: (i) => _inspector.selectChild(i)
                onDeselectChild: (i) => _inspector.deselectChild(i)
                onSelectAll: _inspector.selectAll()
                onClearSelection: _inspector.clearSelection()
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
                      ? qsTr("%1 — %2").arg(_inspector.name).arg(_inspector.roleName)
                      : qsTr("No selection")
                color: Theme.textSecondary
                font.pixelSize: Theme.fontLabel
                elide: Text.ElideRight
                Layout.fillWidth: true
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
