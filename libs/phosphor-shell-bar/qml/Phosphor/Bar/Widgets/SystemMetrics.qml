// SPDX-FileCopyrightText: 2026 fuddlesworth
// SPDX-License-Identifier: LGPL-2.1-or-later
import QtQuick
import QtQuick.Controls.Basic
import Phosphor.Theme
import Phosphor.Shell

AbstractButton {
    id: root
    property real railT: 0.8
    property bool expanded: false
    signal activated
    implicitWidth: readings.implicitWidth + 10
    implicitHeight: 34
    leftPadding: 5
    rightPadding: 5
    Accessible.name: qsTr("System stats. %1").arg(StatsModel.metrics.map(metric => StatsModel.label(metric) + " " + (metric === "network" ? StatsModel.rate(StatsModel.network.down) : StatsModel.reading(metric))).join(", "))
    onClicked: activated()
    onVisibleChanged: SystemStats.watch(root, visible)
    Component.onCompleted: SystemStats.watch(root, visible)
    Component.onDestruction: SystemStats.watch(root, false)
    background: Rectangle {
        radius: 8
        color: root.expanded ? Qt.tint(Appearance.card, Qt.alpha(Appearance.stops[1], 0.1)) : root.hovered ? Appearance.card : Qt.alpha(Appearance.recess, 0.22)
        border.width: root.visualFocus || root.expanded ? 1 : 0
        border.color: root.visualFocus ? Appearance.text : Appearance.outline
    }

    HoverHandler {
        id: hover
    }

    component MetricBar: Item {
        id: bar

        property int percent: 0
        property real peak: 0

        width: 2
        height: 16

        onPercentChanged: {
            if (percent > peak) {
                // A new high jumps instantly; nothing to decay toward yet.
                // Strictly greater, or an idle metric (0 == 0) restarts the
                // 4 s release on every tick and it never actually runs.
                peakRelease.stop();
                peak = percent;
            } else if (peak > percent) {
                // Re-target the decay at the new, lower live value. The `to`
                // binding is read when the animation STARTS, so without a
                // restart here the mark holds at the peak forever: the only
                // previous restart was at the instant peak == percent, where
                // from == to and the run was a no-op.
                peakRelease.restart();
            }
        }

        // Peak releases toward the live value over 4 s.
        NumberAnimation {
            id: peakRelease

            target: bar
            property: "peak"
            to: bar.percent
            duration: 4000
            easing: Motion.release
        }

        Rectangle {
            anchors.bottom: parent.bottom
            width: 2
            height: Math.max(1, parent.height * bar.percent / 100)
            color: bar.percent > 90 ? Spectrum.focus : Spectrum.at(root.railT)
            opacity: 0.85

            Behavior on height {
                NumberAnimation {
                    duration: Motion.duration_release
                    easing: Motion.release
                }
            }
        }
        Rectangle {
            anchors.bottom: parent.bottom
            anchors.bottomMargin: Math.min(parent.height - 1, parent.height * bar.peak / 100)
            width: 2
            height: 1
            color: Spectrum.focus
            opacity: 0.6
        }
    }

    Row {
        id: row

        spacing: 3

        MetricBar {
            percent: usage.cpuPercent
        }
        MetricBar {
            percent: usage.memoryPercent
        }

        TabularText {
            Accessible.ignored: true
            text: usage.cpuPercent + "% " + usage.memoryPercent + "%"
            color: Appearance.muted
            font.pixelSize: Tokens.font_size_label_m
            anchors.verticalCenter: parent.verticalCenter
            visible: opacity > 0
            opacity: hover.hovered ? 1 : 0
            width: hover.hovered ? implicitWidth + Tokens.spacing_xs : 0
            clip: true

            Behavior on opacity {
                NumberAnimation {
                    duration: hover.hovered ? Motion.duration_enter_content : Motion.duration_release
                    easing: hover.hovered ? Motion.reveal : Motion.release
                }
            }
            Behavior on width {
                NumberAnimation {
                    duration: hover.hovered ? Motion.duration_enter_content : Motion.duration_release
                    easing: hover.hovered ? Motion.reveal : Motion.release
                }
            }
        }
    }
    ToolTip.visible: hovered
    ToolTip.delay: 800
    ToolTip.text: qsTr("System stats")
}
