import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts
import QtQuick.Dialogs
import org.deepin.dtk 1.0 as D
import A11yInspector 1.0

// Event Monitor tab: checkbox tree of AT-SPI event classes driving dynamic
// registration on the shared EventListener, plus a live, filterable log.
// Clicking a log row jumps to its source accessible in the tree.
Item {
    id: root

    signal jumpToSource(var handle)
    signal toastRequested(string message)

    // Static event catalog. Group rows register the bare class prefix
    // ("object"); leaf rows register "<class>:<name>". focus: is a single
    // event, so it has no leaves.
    readonly property var eventClasses: [
        { name: "focus", events: [] },
        { name: "object", events: [
            "property-change", "state-changed", "children-changed",
            "bounds-changed", "value-changed", "selection-changed",
            "text-changed", "text-caret-moved", "text-selection-changed",
            "active-descendant-changed", "announcement"
        ] },
        { name: "window", events: [
            "activate", "deactivate", "create", "destroy", "maximize",
            "minimize", "restore", "move", "resize", "close"
        ] },
        { name: "mouse", events: ["button", "abs", "rel"] },
        { name: "document", events: [
            "load-complete", "load-stopped", "reload",
            "content-changed", "attributes-changed", "page-changed"
        ] }
    ]

    property var expandedMap: ({})
    property var checkedMap: ({})
    property var eventRows: []

    function fullName(className, eventName) {
        return eventName.length > 0 ? className + ":" + eventName : className
    }

    function rebuildEventRows() {
        const rows = []
        for (const cls of eventClasses) {
            const classChecked = !!checkedMap[cls.name]
            rows.push({ isGroup: true, className: cls.name, display: cls.name,
                        fullName: cls.name, checked: classChecked,
                        builtin: false, dimmed: false,
                        expanded: !!expandedMap[cls.name] })
            if (!expandedMap[cls.name])
                continue
            for (const ev of cls.events) {
                const full = fullName(cls.name, ev)
                const isBuiltin = _eventMonitor.isBuiltinEvent(full)
                rows.push({ isGroup: false, className: cls.name, display: ev,
                            fullName: full,
                            checked: classChecked || !!checkedMap[full] || isBuiltin,
                            builtin: isBuiltin, dimmed: classChecked,
                            expanded: false })
            }
        }
        eventRows = rows
    }

    function toggleRegistration(full, on) {
        checkedMap[full] = on
        _eventMonitor.setEventEnabled(full, on)
        rebuildEventRows()
    }

    Component.onCompleted: {
        // Sync local state from registrations that already exist (the tree's
        // builtin listeners show up as checked, disabled leaves).
        for (const cls of eventClasses) {
            checkedMap[cls.name] = _eventMonitor.isEventEnabled(cls.name)
            for (const ev of cls.events)
                checkedMap[fullName(cls.name, ev)] = _eventMonitor.isEventEnabled(fullName(cls.name, ev))
        }
        rebuildEventRows()
    }

    FileDialog {
        id: saveDialog
        fileMode: FileDialog.SaveFile
        nameFilters: [qsTr("Log files (*.log)"), qsTr("All files (*)")]
        defaultSuffix: "log"
        onAccepted: {
            if (!_eventMonitor.saveToFile(selectedFile))
                root.toastRequested(qsTr("Failed to save log"))
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.leftMargin: Theme.pagePadding
        anchors.rightMargin: Theme.pagePadding
        anchors.topMargin: Theme.spacingMd
        anchors.bottomMargin: Theme.spacingMd
        spacing: Theme.contentGap

        // Toolbar.
        RowLayout {
            Layout.fillWidth: true
            spacing: Theme.spacingMd

            QQC2.Label {
                text: qsTr("Application:")
                color: Theme.textSecondary
                font.pixelSize: Theme.fontLabel
            }

            D.ComboBox {
                id: appCombo
                Layout.preferredWidth: 220
                model: [qsTr("All applications")]
                onActivated: (index) => {
                    _eventMonitor.applicationFilter = index <= 0 ? "" : model[index]
                }
                Component.onCompleted: {
                    popup.aboutToShow.connect(() => {
                        const current = appCombo.currentIndex > 0 ? appCombo.model[appCombo.currentIndex] : ""
                        const apps = _eventMonitor.applicationNames()
                        appCombo.model = [qsTr("All applications")].concat(apps)
                        appCombo.currentIndex = Math.max(0, apps.indexOf(current) + 1)
                    })
                }
            }

            D.CheckBox {
                text: qsTr("Include this app")
                checked: _eventMonitor.includeSelf
                onToggled: _eventMonitor.includeSelf = checked
            }

            D.CheckBox {
                id: followCheck
                text: qsTr("Follow")
                checked: true
                onToggled: if (checked) logView.positionViewAtEnd()
            }

            Item { Layout.fillWidth: true }

            D.Button {
                text: _eventMonitor.paused ? qsTr("Resume") : qsTr("Pause")
                checkable: true
                checked: _eventMonitor.paused
                onToggled: _eventMonitor.paused = checked
            }

            D.Button {
                text: qsTr("Clear")
                onClicked: _eventMonitor.clear()
            }

            D.RecommandButton {
                text: qsTr("Save…")
                onClicked: saveDialog.open()
            }
        }

        // Event classes | log.
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            // Checkbox tree of event classes.
            Rectangle {
                Layout.fillHeight: true
                Layout.preferredWidth: 260
                radius: Theme.radiusSm
                color: Theme.cardBg
                border.width: 1
                border.color: Theme.border

                ListView {
                    id: eventTree
                    anchors.fill: parent
                    anchors.margins: Theme.spacingSm
                    clip: true
                    model: root.eventRows

                    delegate: Item {
                        width: eventTree.width
                        implicitHeight: 30

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: modelData.isGroup ? 0 : Theme.spacingLg
                            spacing: Theme.spacingXs

                            QQC2.Label {
                                visible: modelData.isGroup
                                text: modelData.expanded ? "▾" : "▸"
                                color: Theme.textMuted
                                font.pixelSize: Theme.fontLabel
                                Layout.preferredWidth: 16

                                TapHandler {
                                    onTapped: {
                                        expandedMap[modelData.className] = !modelData.expanded
                                        rebuildEventRows()
                                    }
                                }
                            }

                            D.CheckBox {
                                Layout.fillWidth: true
                                text: modelData.display
                                font.pixelSize: Theme.fontLabel
                                checked: modelData.checked
                                enabled: !modelData.builtin && !modelData.dimmed
                                onToggled: root.toggleRegistration(modelData.fullName, checked)
                            }
                        }
                    }
                }
            }

            Item { Layout.preferredWidth: Theme.contentGap }

            // Log list.
            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: Theme.radiusSm
                color: Theme.cardBg
                border.width: 1
                border.color: Theme.border

                ListView {
                    id: logView
                    anchors.fill: parent
                    anchors.margins: Theme.spacingXs
                    clip: true
                    model: _eventMonitor

                    onCountChanged: {
                        if (followCheck.checked)
                            positionViewAtEnd()
                    }

                    delegate: Rectangle {
                        id: logRow
                        width: logView.width
                        implicitHeight: 28
                        radius: Theme.radiusSm
                        color: hoverHandler.hovered ? Theme.rowHover : "transparent"

                        required property int index
                        required property string time
                        required property string type
                        required property string sourceName
                        required property string sourceRole
                        required property string appName
                        required property string details
                        required property var handle

                        HoverHandler { id: hoverHandler }

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: Theme.spacingSm
                            anchors.rightMargin: Theme.spacingSm
                            spacing: Theme.spacingMd

                            QQC2.Label {
                                text: logRow.time
                                color: Theme.textMuted
                                font.pixelSize: Theme.fontCaption
                                font.family: Theme.fontMono
                                Layout.preferredWidth: 84
                            }

                            QQC2.Label {
                                text: logRow.type
                                color: Theme.textPrimary
                                font.pixelSize: Theme.fontCaption
                                font.family: Theme.fontMono
                                elide: Text.ElideRight
                                Layout.preferredWidth: 300
                            }

                            QQC2.Label {
                                text: logRow.sourceName.length > 0
                                      ? qsTr("%1 (%2)").arg(logRow.sourceName).arg(logRow.sourceRole)
                                      : logRow.sourceRole
                                color: Theme.textSecondary
                                font.pixelSize: Theme.fontCaption
                                elide: Text.ElideRight
                                Layout.fillWidth: true
                            }

                            QQC2.Label {
                                text: logRow.appName
                                color: Theme.textMuted
                                font.pixelSize: Theme.fontCaption
                                elide: Text.ElideRight
                                Layout.preferredWidth: 120
                            }

                            QQC2.Label {
                                text: logRow.details
                                color: Theme.textMuted
                                font.pixelSize: Theme.fontCaption
                                font.family: Theme.fontMono
                                elide: Text.ElideRight
                                Layout.preferredWidth: 180
                            }
                        }

                        TapHandler {
                            onTapped: {
                                if (logRow.handle)
                                    root.jumpToSource(logRow.handle)
                            }
                        }
                    }
                }

                QQC2.Label {
                    anchors.centerIn: parent
                    visible: logView.count === 0
                    text: qsTr("No events yet — enable event classes on the left.")
                    color: Theme.textMuted
                    font.pixelSize: Theme.fontLabel
                }
            }
        }
    }
}
