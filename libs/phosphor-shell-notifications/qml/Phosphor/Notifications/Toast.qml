// SPDX-FileCopyrightText: 2026 fuddlesworth
// SPDX-License-Identifier: LGPL-2.1-or-later
import QtQuick
import Phosphor.Theme
import Phosphor.Widgets

Item {
    id: root
    property var notification: ({})
    property var backend: null
    property Component decoration: null
    property bool previews: Appearance.notificationPreviews
    property int timeout: notification.timeout === undefined ? 5000 : notification.timeout
    readonly property bool held: card.held
    signal dismissed
    signal openCenterRequested
    signal pauseRequested(bool paused)
    implicitWidth: 396
    implicitHeight: card.implicitHeight + 45
    DecorationSlot {
        anchors.fill: parent
        component: root.decoration
        contentItem: surface
        surfacePath: "shell.phosphor.notification"
        focused: root.held
        layeredStages: true
    }
    ShellSurface {
        id: surface
        property bool shaderAnchor: true
        anchors.fill: parent
        accented: true
        border.color: root.notification.urgency === 2 ? Qt.alpha(Appearance.stops[3], 0.45) : Appearance.outline
    }
    NotificationCard {
        id: card
        width: parent.width
        height: implicitHeight
        // The card fades as it travels, and settles back on release.
        opacity: swipe.active ? Math.max(0.2, 1 - Math.max(0, swipe.translation.x) / (2 * toast.swipeThreshold)) : 1

        Behavior on anchors.horizontalCenterOffset {
            enabled: !swipe.active
            SettleAnimation {}
        }

        DragHandler {
            id: swipe

            target: null
            yAxis.enabled: false
            xAxis.minimum: 0
            onActiveChanged: {
                if (!active && translation.x >= toast.swipeThreshold)
                    toast.dismissed();
            }
        }

        ShellSurface {
            anchors.fill: parent
            railT: toast.t
        }

        RowLayout {
            id: row

            anchors.fill: parent
            anchors.margins: Tokens.spacing_m
            spacing: Tokens.spacing_m

            Rectangle {
                visible: String(toast.imageSource) !== ""
                Layout.preferredWidth: 40
                Layout.preferredHeight: 40
                Layout.alignment: Qt.AlignTop
                radius: Tokens.radius_edge
                clip: true
                color: Appearance.card

                Image {
                    anchors.fill: parent
                    source: toast.imageSource
                    fillMode: Image.PreserveAspectCrop
                    asynchronous: true
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignVCenter
                spacing: Tokens.spacing_xxs

                Text {
                    visible: toast.appName !== ""
                    text: toast.appName
                    // Sender-controlled. The fdo spec allows the markup subset
                    // in the body only, so everything else stays plain.
                    textFormat: Text.PlainText
                    color: Appearance.muted
                    font.family: Tokens.font_family_ui
                    font.pixelSize: Tokens.font_size_label_s
                    font.weight: Tokens.font_weight_medium
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }

                Text {
                    visible: toast.summary !== ""
                    text: toast.summary
                    // Sender-controlled, and plain text per the fdo spec.
                    textFormat: Text.PlainText
                    color: Appearance.text
                    font.family: Tokens.font_family_ui
                    font.pixelSize: Tokens.font_size_body_l
                    font.weight: Tokens.font_weight_demibold
                    wrapMode: Text.WordWrap
                    maximumLineCount: 2
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }

                Text {
                    visible: toast.body !== ""
                    text: toast.body
                    color: Appearance.muted
                    font.family: Tokens.font_family_ui
                    font.pixelSize: Tokens.font_size_body_m
                    textFormat: Text.StyledText
                    wrapMode: Text.WordWrap
                    maximumLineCount: 4
                    elide: Text.ElideRight
                    Layout.fillWidth: true
                }
            }

            Item {
                id: closeButton

                Layout.preferredWidth: 22
                Layout.preferredHeight: 22
                Layout.alignment: Qt.AlignTop

                Accessible.role: Accessible.Button
                Accessible.name: qsTr("Dismiss notification")
                Accessible.onPressAction: toast.dismissed()

                Shape {
                    anchors.centerIn: parent
                    width: 12
                    height: 12
                    preferredRendererType: Shape.CurveRenderer
                    opacity: closeHover.hovered ? 1 : 0.6

                    ShapePath {
                        fillColor: "transparent"
                        strokeColor: Appearance.text
                        strokeWidth: 1.4
                        capStyle: ShapePath.RoundCap

                        PathSvg {
                            path: "M 1 1 L 11 11 M 11 1 L 1 11"
                        }
                    }
                }

                HoverHandler {
                    id: closeHover
                }

                TapHandler {
                    onTapped: toast.dismissed()
                }
            }
        }
    }
    Timer {
        interval: Math.max(1, root.timeout)
        running: root.timeout > 0 && !root.held
        onTriggered: root.dismissed()
    }
}
