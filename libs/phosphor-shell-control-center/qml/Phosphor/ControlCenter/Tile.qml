// SPDX-FileCopyrightText: 2026 fuddlesworth
// SPDX-License-Identifier: LGPL-2.1-or-later
// Continuous split-action connection row. State follows the service.

import QtQuick
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import Phosphor.Theme
import Phosphor.Widgets

Item {
    id: root

    property string iconName: ""
    property string label: ""
    property string sublabel: ""
    property bool active: false
    // A request is in flight and the service has not echoed yet: the
    // underline goes purple (the state axis' "pending").
    property bool pending: false
    property bool available: true
    property string detailTitle: ""
    property Component detailContent: null
    property bool detailEnabled: true
    /// The bar panel this card drills into, by the bar-widget id that
    /// opens it ("network", "bluetooth", "audio"). Set instead of
    /// `detailContent` when the full view already exists as a panel: the
    /// chip on the bar and the card in here then open the SAME surface
    /// rather than two views of the same service drifting apart.
    property string detailPanelId: ""

    readonly property bool hasDetail: root.detailEnabled && (root.detailContent !== null || root.detailPanelId !== "")
    // Layout hint read by ControlCenter. Every rail spans the pane.
    // Whether this tile wants the grid's full width. A toggle is a card in
    // a column; a level (volume, brightness) reads better across the row,
    // because its underline IS its control and a longer line is a finer one.
    property bool spansRow: false
    /// Where this card sits on the shared field, 0..1. The host sets it from
    /// the card's position in the grid, so a row of cards steps along the
    /// spectrum instead of each one picking a colour.
    property real railT: 0.5

    signal toggled
    signal detailRequested

    implicitWidth: 320
    // A card, not a rail. The floor is what keeps a card legible in a
    // narrow zone; the grid stretches it from there to fill the pane, which
    // is the whole point of the change — the control center is placed as a
    // TILE and gets whatever the zone is, so content that hugs the top left
    // two thirds of it empty.
    implicitHeight: Math.max(92, content.implicitHeight + Tokens.spacing_l * 2)
    // A card clips: the grid can hand it less height than its content wants
    // on a short zone, and text escaping the outline reads as a rendering
    // fault rather than as a tight fit.
    clip: true
    opacity: root.available ? 1 : StateLayer.disabled_content

    activeFocusOnTab: true

    Accessible.role: Accessible.Button
    Accessible.name: root.label
    Accessible.description: root.available ? root.sublabel : (root.sublabel.length > 0 ? qsTr("%1, unavailable").arg(root.sublabel) : qsTr("Unavailable"))
    Accessible.onPressAction: root._activate()

    Keys.onSpacePressed: event => root._activateFromKey(event)
    Keys.onReturnPressed: event => root._activateFromKey(event)
    Keys.onEnterPressed: event => root._activateFromKey(event)

    function _activate(): void {
        if (root.available)
            root.toggled();
    }

    function _activateFromKey(event: var): void {
        if (event.isAutoRepeat)
            return;
        if (!root.available)
            return;
        root.toggled();
        event.accepted = true;
    }

    Rectangle {
        anchors.fill: parent
        radius: Appearance.radius * 0.6
        color: root && root.active ? Qt.tint(Appearance.card, Qt.alpha(Appearance.accent, 0.12)) : Appearance.card
        border.width: 1
        border.color: root.activeFocus ? Appearance.text : Appearance.outline
    }

    Item {
        anchors.fill: parent
        anchors.rightMargin: root.hasDetail ? 44 : 0
        HoverHandler {
            id: hover
            enabled: root.available
            cursorShape: Qt.PointingHandCursor
        }
        TapHandler {
            enabled: root.available
            onTapped: root._activate()
        }
    }

    // The card's edge. A stroke, never a fill (R1) and never a shadow (R2):
    // what separates one card from the next is its outline sampling the
    // shared field, and it brightens rather than filling when the tile is
    // on.
    SpectrumStroke {
        anchors.fill: parent
        radius: Tokens.radius_tile
        t: root.railT
        active: root.active || hover.hovered
    }

    ColumnLayout {
        id: content
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.margins: Tokens.spacing_s
        anchors.bottomMargin: Tokens.spacing_s + 2
        spacing: Tokens.spacing_xs

        Kirigami.Icon {
            source: root.iconName
            isMask: true
            color: Theme.on_surface
            opacity: root.active ? 1 : 0.55
            Layout.preferredWidth: 20
            Layout.preferredHeight: 20
        }

        // Pushes the foot to the bottom, so a row of cards shares one
        // baseline however tall the grid stretches them. Collapses first
        // when the zone is short, which is what keeps the foot inside the
        // card instead of overflowing it.
        Item {
            Layout.fillHeight: true
            Layout.minimumHeight: 0
        }

        // Label and value on ONE line rather than stacked: two stacked text
        // rows plus the glyph need more height than a card gets in a short
        // zone, and the value was rendering outside the card's bottom edge.
        RowLayout {
            Layout.fillWidth: true
            spacing: Tokens.spacing_xs

            Text {
                Accessible.ignored: true
                text: root.label
                color: Theme.on_surface
                font.family: Tokens.font_family_ui
                font.pixelSize: Tokens.font_size_body_m
                font.weight: Tokens.font_weight_medium
                elide: Text.ElideRight
                Layout.fillWidth: true
            }

            TabularText {
                Accessible.ignored: true
                text: root.sublabel
                color: Theme.on_surface_variant
                font.pixelSize: Tokens.font_size_label_s
                elide: Text.ElideRight
                visible: root.sublabel !== ""
                Layout.maximumWidth: root.width * 0.5
            }
        }
    }

    // The state light: the 2 px underline IS the toggle.
    Rectangle {
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.leftMargin: Tokens.radius_tile
        anchors.rightMargin: Tokens.radius_tile
        anchors.bottomMargin: 1
        height: 2
        color: root.pending ? Spectrum.pending : (root.active ? Spectrum.active : Theme.on_surface)
        opacity: root.active || root.pending ? (hover.hovered ? 1 : 0.9) : (hover.hovered ? 0.45 : 0.25)

        Behavior on color {
            ColorAnimation {
                duration: Motion.duration_enter_content
                easing: Motion.reveal
            }
            Text {
                Accessible.ignored: true
                Layout.fillWidth: true
                visible: root.sublabel !== ""
                text: root.sublabel
                color: Appearance.muted
                font.family: Tokens.font_family_ui
                font.pixelSize: Math.round((9) * Appearance.textScale)
                elide: Text.ElideRight
            }
        }
    }

    // One continuous surface with a separate, full-height details target.
    // The divider is inset; the end cap has no second rounded background.
    Item {
        id: chevron
        anchors.right: parent.right
        height: parent.height
        width: 44
        visible: root.hasDetail
        activeFocusOnTab: true
        Accessible.role: Accessible.Button
        Accessible.name: qsTr("%1 details").arg(root.label)
        Accessible.onPressAction: root.detailRequested()
        Keys.onSpacePressed: event => {
            if (!event.isAutoRepeat)
                root.detailRequested();
            event.accepted = true;
        }
        Keys.onReturnPressed: event => {
            if (!event.isAutoRepeat)
                root.detailRequested();
            event.accepted = true;
        }
        Rectangle {
            anchors.left: parent.left
            anchors.verticalCenter: parent.verticalCenter
            width: 1
            height: parent.height * 0.5
            color: Appearance.outline
        }
        Rectangle {
            anchors.fill: parent
            anchors.margins: 5
            radius: Math.max(3, Appearance.radius - 8)
            color: detailsHover.hovered ? Qt.alpha(Appearance.text, 0.07) : "transparent"
            border.width: chevron.activeFocus ? 1 : 0
            border.color: Appearance.text
        }
        ShellIcon {
            anchors.centerIn: parent
            width: 16
            height: 16
            source: root.LayoutMirroring.enabled ? "go-previous-symbolic" : "go-next-symbolic"
            isMask: true
            color: Appearance.text
        }
        HoverHandler {
            id: detailsHover
            cursorShape: Qt.PointingHandCursor
        }
        TapHandler {
            gesturePolicy: TapHandler.ReleaseWithinBounds
            onTapped: root.detailRequested()
        }
    }
}
