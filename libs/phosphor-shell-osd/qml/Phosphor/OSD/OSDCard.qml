// SPDX-FileCopyrightText: 2026 fuddlesworth
// SPDX-License-Identifier: LGPL-2.1-or-later
import QtQuick
import Phosphor.Theme
import Phosphor.Widgets

Item {
    id: card
    enum Edge {
        Bottom,
        Top,
        Right
    }
    property Component icon: null
    property string label: ""
    property bool showProgress: false
    property real progress: 0
    property int edge: OSDCard.Bottom
    property real reveal: 1
    property Component decoration: null
    readonly property bool _vertical: edge === OSDCard.Right
    readonly property real _fraction: Math.max(0, Math.min(1, progress))
    readonly property real _length: _vertical ? height : width
    readonly property real _fill: showProgress ? _fraction : 1
    implicitWidth: _vertical ? 40 : 400
    implicitHeight: _vertical ? 400 : 40
    Accessible.role: Accessible.AlertMessage
    Accessible.name: showProgress ? qsTr("%1, %2 percent").arg(label).arg(Math.round(_fraction * 100)) : label

    // Track: the whole edge at rest opacity.
    Rectangle {
        visible: card.showProgress
        x: card._vertical ? card.width - 3 : 0
        y: card._vertical ? 0 : card.height - 3
        width: card._vertical ? 3 : card.width
        height: card._vertical ? card.height : 3
        color: Appearance.text
        opacity: 0.12 * card.reveal
    }

    // The band. Grows from its source point (the edge's start) to the
    // value; `reveal` scales it for enter/retract.
    Rectangle {
        id: band
        property bool shaderAnchor: true
        property real _len: card._length * card._fill * card.reveal
        x: card._vertical ? card.width - 5 : 0
        y: card._vertical ? card.height - _len : card.height - 5
        width: card._vertical ? 5 : _len
        height: card._vertical ? _len : 5
        gradient: Gradient {
            orientation: card._vertical ? Gradient.Vertical : Gradient.Horizontal
            GradientStop {
                position: 0
                color: Appearance.stops[0]
            }
            GradientStop {
                position: 0.34
                color: Appearance.stops[1]
            }
            GradientStop {
                position: 0.68
                color: Appearance.stops[2]
            }
            GradientStop {
                position: 1
                color: Appearance.stops[3]
            }
        }
        Behavior on _len {
            SettleAnimation {}
        }
    }
    DecorationSlot {
        anchors.fill: parent
        component: card.decoration
        contentItem: band
        surfacePath: "shell.phosphor.osd"
        focused: card.reveal > 0
    }

    ShellSurface {
        x: readout.x - 10
        y: readout.y - 6
        width: readout.width + 20
        height: readout.height + 12
        radius: Math.min(Appearance.radius, height / 2)
        accented: false
        opacity: card.reveal
    }

    // Glyph + readout riding the fill point.
    Row {
        id: readout

        spacing: Tokens.spacing_s
        opacity: card.reveal
        x: card._vertical ? card.width - width - 8 : Math.max(0, Math.min(card.width - width, band._len - width / 2))
        y: card._vertical ? Math.max(0, Math.min(card.height - height, card.height - band._len - height / 2)) : card.height - 3 - height - 6

        Loader {
            anchors.verticalCenter: parent.verticalCenter
            sourceComponent: card.icon
        }

        // The readout rides a window's edge with no ground of its own
        // (A3 §4), so a 1 px outline in the void colour keeps the figure
        // legible over a light window as well as a dark one.
        TabularText {
            anchors.verticalCenter: parent.verticalCenter
            visible: card.showProgress
            text: Math.round(card._fraction * 100)
            font.pixelSize: Tokens.font_size_display_m
            font.weight: Tokens.font_weight_medium
            style: Text.Outline
            styleColor: Appearance.recess
            tickOnChange: true
            t: card._fraction
        }

        Text {
            anchors.verticalCenter: parent.verticalCenter
            visible: !card.showProgress
            Accessible.ignored: true
            text: card.label
            color: Appearance.muted
            style: Text.Outline
            styleColor: Appearance.recess
            font.family: Tokens.font_family_ui
            font.pixelSize: Tokens.font_size_label_m
            font.capitalization: Font.AllUppercase
            font.letterSpacing: 1
        }
    }
}
