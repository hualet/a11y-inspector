import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import org.deepin.dtk 1.0 as D
import A11yInspector 1.0

// Bookmark manager dialog: jump to or delete persisted bookmarks. Opened
// from the Bookmarks submenu.
QQC2.Dialog {
    id: root

    modal: true
    anchors.centerIn: parent
    width: 560
    height: 400
    padding: 0

    signal jumpRequested(var handle)

    Rectangle {
        anchors.fill: parent
        color: Theme.bg
        radius: Theme.radiusMd

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: Theme.pagePadding
            spacing: Theme.contentGap

            QQC2.Label {
                text: qsTr("Bookmarks")
                color: Theme.textStrong
                font.pixelSize: Theme.fontTitle
                font.weight: Theme.fontWeightSemiBold
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: Theme.radiusSm
                color: Theme.cardBg
                border.width: 1
                border.color: Theme.border

                ListView {
                    id: list
                    anchors.fill: parent
                    anchors.margins: Theme.spacingSm
                    clip: true
                    spacing: Theme.spacingXs
                    model: _bookmarks

                    delegate: Rectangle {
                        width: list.width
                        implicitHeight: 44
                        radius: Theme.radiusSm
                        color: Theme.surfaceSubtle

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: Theme.spacingSm
                            anchors.rightMargin: Theme.spacingSm
                            spacing: Theme.spacingSm

                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 2

                                QQC2.Label {
                                    text: model.label
                                    color: Theme.textPrimary
                                    font.pixelSize: Theme.fontBody
                                    elide: Text.ElideRight
                                    Layout.fillWidth: true
                                }

                                QQC2.Label {
                                    text: model.appName + (model.path.length > 0 ? "  ·  " + model.path : "")
                                    color: Theme.textMuted
                                    font.pixelSize: Theme.fontCaption
                                    font.family: Theme.fontMono
                                    elide: Text.ElideRight
                                    Layout.fillWidth: true
                                }
                            }

                            D.Button {
                                text: qsTr("Jump")
                                onClicked: root.jumpRequested(_bookmarks.resolve(model.index))
                            }

                            D.Button {
                                text: qsTr("Delete")
                                onClicked: _bookmarks.removeAt(model.index)
                            }
                        }
                    }
                }

                QQC2.Label {
                    anchors.centerIn: parent
                    visible: list.count === 0
                    text: qsTr("No bookmarks yet")
                    color: Theme.textMuted
                    font.pixelSize: Theme.fontLabel
                }
            }

            RowLayout {
                Layout.fillWidth: true

                Item { Layout.fillWidth: true }

                D.Button {
                    text: qsTr("Close")
                    onClicked: root.close()
                }
            }
        }
    }
}
