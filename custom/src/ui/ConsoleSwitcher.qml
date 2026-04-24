// SPDX-License-Identifier: GPL-3.0-or-later
//
// ConsoleSwitcher — tabbed container for the six M130 consoles.
//
// Shown by FlyViewCustomLayer.qml once `m130Access.loggedIn === true`. The
// switcher exposes role-aware tabs; tabs outside the operator's role are
// disabled rather than hidden so the operator can see what is gated.
//
// Covered requirements:
//   REQ-M130-GCS-UI-001  (multiple consoles)
//   REQ-M130-GCS-UI-004  (ScreenTools sizing)
//   REQ-M130-GCS-UI-005  (QGCPalette colors)
//   REQ-M130-GCS-UI-008  (master caution visible at all times — overlay
//                         rendered independently of the selected tab by
//                         FlyViewCustomLayer stack)

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

import QGroundControl
import QGroundControl.Controls
import QGroundControl.ScreenTools
import QGroundControl.Palette

Rectangle {
    id: _root
    anchors.fill: parent
    color: qgcPal.window

    readonly property QGCPalette qgcPal: QGCPalette { colorGroupEnabled: true }
    readonly property real _fw: ScreenTools.defaultFontPixelWidth
    readonly property real _fh: ScreenTools.defaultFontPixelHeight

    // Ordered role floors for each console. Entries mirror Role.h
    // (None=0, Observer=1, Operator=2, FlightDirector=3, SafetyOfficer=4,
    // RangeSafety=5, Admin=6). A tab is enabled when the current role is
    // numerically >= the floor.
    readonly property var _roleRank: ({
        "NONE":            0,
        "OBSERVER":        1,
        "OPERATOR":        2,
        "FLIGHT_DIRECTOR": 3,
        "SAFETY_OFFICER":  4,
        "RANGE_SAFETY":    5,
        "ADMIN":           6,
    })

    function _rank(name) {
        const r = _roleRank[name]
        return r === undefined ? 0 : r
    }

    readonly property var _consoles: [
        { label: qsTr("Operations"),    minRole: 2, src: "qrc:/Custom/qml/views/operations/OperationsConsole.qml" },
        { label: qsTr("Pre-Launch"),    minRole: 2, src: "qrc:/Custom/qml/views/prelaunch/PreLaunchConsole.qml" },
        { label: qsTr("Range Safety"),  minRole: 5, src: "qrc:/Custom/qml/views/rangesafety/RangeSafetyConsole.qml" },
        { label: qsTr("Tuning"),        minRole: 3, src: "qrc:/Custom/qml/views/tuning/TuningConsole.qml" },
        { label: qsTr("Analysis"),      minRole: 1, src: "qrc:/Custom/qml/views/analysis/AnalysisConsole.qml" },
        { label: qsTr("Admin"),         minRole: 6, src: "qrc:/Custom/qml/views/admin/AdminConsole.qml" },
    ]

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        // ── Top bar: tabs + current user + logout ──────────────────────────
        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: _fh * 2.4
            color: qgcPal.windowShadeDark

            RowLayout {
                anchors.fill: parent
                anchors.leftMargin: _fw
                anchors.rightMargin: _fw
                spacing: _fw * 0.6

                TabBar {
                    id: _tabs
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    currentIndex: 0
                    Repeater {
                        model: _root._consoles
                        TabButton {
                            text: modelData.label
                            enabled: _root._rank(m130Access ? m130Access.roleName : "NONE") >= modelData.minRole
                            opacity: enabled ? 1.0 : 0.45
                        }
                    }
                }

                QGCLabel {
                    text: m130Access
                          ? qsTr("%1 · %2").arg(m130Access.userId).arg(m130Access.roleName)
                          : ""
                    color: qgcPal.text
                }

                QGCButton {
                    text: qsTr("Log out")
                    onClicked: { if (m130Access) m130Access.logout() }
                }
            }
        }

        // ── Selected console ───────────────────────────────────────────────
        Item {
            id: _stage
            Layout.fillWidth: true
            Layout.fillHeight: true

            Loader {
                id: _pageLoader
                anchors.fill: parent
                asynchronous: true
                source: (_tabs.currentIndex >= 0 && _tabs.currentIndex < _root._consoles.length)
                        ? _root._consoles[_tabs.currentIndex].src
                        : ""
                onStatusChanged: {
                    if (status === Loader.Error) {
                        console.warn("ConsoleSwitcher failed to load", source)
                    }
                }
            }
        }
    }
}
