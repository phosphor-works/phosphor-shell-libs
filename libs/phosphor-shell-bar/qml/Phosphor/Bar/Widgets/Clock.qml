// SPDX-FileCopyrightText: 2026 fuddlesworth
// SPDX-License-Identifier: LGPL-2.1-or-later
// Phosphor.Bar.Clock, the time bar widget.
//
// Self-contained: owns a SystemClock (minute precision). HH:MM in the
// mono face with tabular figures, so the chip never reflows; the minute
// digit's change is marked by the 2 px spectrum underline tick (05 R7).
// Hover reveals the locale-formatted date to the right, and a press opens
// the dashboard, whose calendar is the full view of what this chip shows
// one line of.

import QtQuick
import QtQuick.Controls.Basic
import Phosphor.Theme
import Phosphor.Shell

AbstractButton {
    id: root

    /// Relayed by BarController as BarRegistry.widgetActivated("clock").
    /// See Network.qml for why this is declared per widget rather than on
    /// BarWidget.
    signal activated

    // Rail-axis hue of this chip, bound by the slot that mounts it.
    property real railT: 0.5

    SystemClock {
        id: clock
        precision: SystemClock.Minutes
    }

    readonly property string _time: clock.hours < 0 ? "" : String(clock.hours).padStart(2, "0") + ":" + String(clock.minutes).padStart(2, "0")
    readonly property string _date: Qt.formatDate(clock.date, Qt.locale().dateFormat(Locale.ShortFormat))

    contentWidth: row.implicitWidth
    contentHeight: row.implicitHeight

    Accessible.role: Accessible.StaticText
    Accessible.name: root._time + " " + root._date

    // Kept as its own handler rather than folded into the trigger's: the
    // date reveal predates the press and is a property of the READOUT, so
    // it must keep working if the trigger is ever gated off.
    HoverHandler {
        id: hover
    }

    ChipTrigger {
        id: trigger

        actionName: qsTr("Show calendar")
        onTriggered: root.activated()
    }

    scale: trigger.pressed ? 0.97 : 1

    Behavior on scale {
        NumberAnimation {
            duration: Motion.duration_tick
            easing: Motion.reveal
        }
    }

    Row {
        id: row

        spacing: Tokens.spacing_s

        TabularText {
            id: timeLabel

            Accessible.ignored: true
            text: root._time
            font.pixelSize: Tokens.font_size_title_s
            font.weight: Tokens.font_weight_medium
            tickOnChange: true
            t: root.railT
        }
    }
    contentItem: Row {
        id: labels
        spacing: 7
        Text {
            Accessible.ignored: true
            text: root._date
            color: Appearance.muted
            font.pixelSize: Tokens.font_size_body_s
            font.family: Tokens.font_family_ui
            font.pixelSize: Math.round((11) * Appearance.textScale)
            anchors.verticalCenter: parent.verticalCenter
        }
        Text {
            text: root.timeText
            color: Appearance.text
            font.family: Tokens.font_family_mono
            font.pixelSize: Math.round((11) * Appearance.textScale)
            anchors.verticalCenter: parent.verticalCenter
        }
    }
}
