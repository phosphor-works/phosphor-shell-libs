// SPDX-FileCopyrightText: 2026 fuddlesworth
// SPDX-License-Identifier: LGPL-2.1-or-later
import QtQuick
import QtQuick.Controls.Basic
import Phosphor.Theme

Button {
    id: root
    property bool primary: false
    // Rose: the prompt is an interruption that grants power (A3 §9e).
    property real t: 1

    signal activated

    readonly property bool hovered: hover.hovered

    implicitWidth: label.implicitWidth
    implicitHeight: label.implicitHeight + Tokens.spacing_xxs + 2

    Accessible.role: Accessible.Button
    Accessible.name: action.text
    Accessible.onPressAction: action.activated()

    Text {
        id: label

        anchors.left: parent.left
        anchors.top: parent.top
        text: action.text
        color: action.primary ? Spectrum.hot : (action.hovered ? Appearance.text : Appearance.muted)
        font.family: Tokens.font_family_ui
        font.pixelSize: Math.round(12 * Appearance.textScale)
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        wrapMode: Text.Wrap
    }
}
