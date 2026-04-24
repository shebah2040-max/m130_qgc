// SPDX-License-Identifier: GPL-3.0-or-later
//
// FlyViewCustomLayer — M130 root UI shell.
//
// QGC's FlyView mounts this component as the operator-facing layer. Prior
// to Pillar 5 this file held the entire aerospace HUD inline; the HUD now
// lives in views/operations/OperationsConsole.qml and this shell simply
// chooses between the login gate and the six-console switcher based on
// `m130Access.loggedIn`.
//
// Covered requirements:
//   REQ-M130-GCS-UI-001  (multiple consoles — via ConsoleSwitcher)
//   REQ-M130-GCS-UI-004  (ScreenTools sizing)
//   REQ-M130-GCS-UI-005  (QGCPalette colors)
//   REQ-M130-GCS-ACC-001..004 (login gate)

import QtQuick
import QtQuick.Controls

Item {
    id: _root
    anchors.fill: parent

    // Kept for QGC FlyView compatibility (referenced by the default layer).
    property var parentToolInsets
    property var totalToolInsets: _totalToolInsets
    property var mapControl

    QtObject {
        id: _totalToolInsets
        property real leftEdgeCenterInset:   0
        property real rightEdgeCenterInset:  0
        property real topEdgeCenterInset:    0
        property real bottomEdgeCenterInset: 0
        property real leftEdgeTopInset:      0
        property real leftEdgeBottomInset:   0
        property real rightEdgeTopInset:     0
        property real rightEdgeBottomInset:  0
        property real topEdgeLeftInset:      0
        property real topEdgeRightInset:     0
        property real bottomEdgeLeftInset:   0
        property real bottomEdgeRightInset:  0
    }

    Loader {
        id: _shellLoader
        anchors.fill: parent
        asynchronous: false
        source: (m130Access && m130Access.loggedIn)
                ? "qrc:/Custom/qml/ui/ConsoleSwitcher.qml"
                : "qrc:/Custom/qml/ui/LoginScreen.qml"
    }
}
