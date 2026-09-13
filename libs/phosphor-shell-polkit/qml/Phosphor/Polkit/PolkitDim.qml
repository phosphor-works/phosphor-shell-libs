// SPDX-FileCopyrightText: 2026 fuddlesworth
// SPDX-License-Identifier: LGPL-2.1-or-later
import QtQuick
import Phosphor.Theme

Item {
    id: dim

    property bool active: false
    // The requester's rect in this item's coordinates, or null.
    property var hole: null

    readonly property real level: 0.2
    readonly property bool holed: dim.hole !== null && dim.hole !== undefined && dim.hole.width > 0 && dim.hole.height > 0

    opacity: dim.active ? 1 : 0
    visible: opacity > 0

    Behavior on opacity {
        NumberAnimation {
            duration: dim.active ? Motion.duration_long_4 : Motion.duration_medium_3
            easing: Motion.release
        }
    }

    // Above the hole.
    Rectangle {
        x: 0
        y: 0
        width: dim.width
        height: dim.holed ? Math.max(0, dim.hole.y) : dim.height
        color: Appearance.recess
        opacity: dim.level
    }

    // Below the hole.
    Rectangle {
        visible: dim.holed
        x: 0
        y: dim.holed ? dim.hole.y + dim.hole.height : 0
        width: dim.width
        height: dim.holed ? Math.max(0, dim.height - y) : 0
        color: Appearance.recess
        opacity: dim.level
    }

    // Left of the hole.
    Rectangle {
        visible: dim.holed
        x: 0
        y: dim.holed ? dim.hole.y : 0
        width: dim.holed ? Math.max(0, dim.hole.x) : 0
        height: dim.holed ? dim.hole.height : 0
        color: Appearance.recess
        opacity: dim.level
    }

    // Right of the hole.
    Rectangle {
        visible: dim.holed
        x: dim.holed ? dim.hole.x + dim.hole.width : 0
        y: dim.holed ? dim.hole.y : 0
        width: dim.holed ? Math.max(0, dim.width - x) : 0
        height: dim.holed ? dim.hole.height : 0
        color: Appearance.recess
        opacity: dim.level
    }
}
