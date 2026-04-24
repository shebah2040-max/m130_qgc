// SPDX-License-Identifier: GPL-3.0-or-later
//
// LoginScreen — operator authentication gate for the M130 fly view.
//
// Shown by FlyViewCustomLayer.qml whenever `m130Access.loggedIn === false`.
// On successful password (and optional TOTP) the controller emits
// stateChanged, FlyViewCustomLayer swaps this component for ConsoleSwitcher.
//
// Covered requirements:
//   REQ-M130-GCS-UI-001  (multiple consoles — gated by login)
//   REQ-M130-GCS-UI-004  (ScreenTools sizing)
//   REQ-M130-GCS-UI-005  (QGCPalette colors — no hardcoded colors)
//   REQ-M130-GCS-ACC-001..004 (auth + lockout via m130Access)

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

    // Driven by the shape of m130Access exposed from CustomPlugin.
    property bool _busy:         false
    property bool _awaitingTotp: m130Access ? m130Access.awaitingTotp : false
    property string _status:     ""

    ColumnLayout {
        anchors.centerIn: parent
        spacing: _fh * 0.8
        width: Math.min(parent.width * 0.8, _fw * 52)

        QGCLabel {
            Layout.alignment: Qt.AlignHCenter
            text: qsTr("M130 Ground Control Station")
            font.pointSize: ScreenTools.largeFontPointSize
        }

        QGCLabel {
            Layout.alignment: Qt.AlignHCenter
            text: qsTr("Operator login required")
            color: qgcPal.textFieldText
            opacity: 0.85
        }

        GridLayout {
            columns: 2
            Layout.fillWidth: true
            columnSpacing: _fw
            rowSpacing: _fh * 0.4

            QGCLabel { text: qsTr("User ID") }
            QGCTextField {
                id: _userField
                Layout.fillWidth: true
                placeholderText: qsTr("e.g. operator")
                enabled: !_root._busy && !_root._awaitingTotp
            }

            QGCLabel { text: qsTr("Password") }
            QGCTextField {
                id: _passField
                Layout.fillWidth: true
                echoMode: TextInput.Password
                enabled: !_root._busy && !_root._awaitingTotp
                onAccepted: _root._attemptLogin()
            }

            QGCLabel {
                text: qsTr("TOTP code")
                visible: _root._awaitingTotp
            }
            QGCTextField {
                id: _totpField
                Layout.fillWidth: true
                visible: _root._awaitingTotp
                focus: _root._awaitingTotp
                placeholderText: qsTr("6-digit code")
                inputMethodHints: Qt.ImhDigitsOnly
                onAccepted: _root._attemptLogin()
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: _fw

            QGCButton {
                Layout.fillWidth: true
                text: _root._awaitingTotp ? qsTr("Verify") : qsTr("Log in")
                enabled: !_root._busy && _userField.text.length > 0 && _passField.text.length > 0
                onClicked: _root._attemptLogin()
            }

            QGCButton {
                Layout.preferredWidth: _fw * 10
                text: qsTr("Cancel")
                visible: _root._awaitingTotp
                onClicked: {
                    if (m130Access) m130Access.logout()
                    _totpField.text = ""
                }
            }
        }

        QGCLabel {
            Layout.alignment: Qt.AlignHCenter
            visible: _root._status.length > 0
            color: qgcPal.warningText
            text: _root._status
            wrapMode: Text.WordWrap
        }
    }

    function _attemptLogin() {
        if (!m130Access) {
            _status = qsTr("Access controller unavailable")
            return
        }
        _busy = true
        const ok = m130Access.login(_userField.text, _passField.text, _totpField.text)
        _busy = false
        if (!ok) {
            _status = m130Access.awaitingTotp
                      ? qsTr("TOTP required for this account")
                      : (m130Access.lastMessage.length > 0
                         ? m130Access.lastMessage
                         : qsTr("Login failed"))
        } else {
            _status = ""
            _userField.text = ""
            _passField.text = ""
            _totpField.text = ""
        }
    }
}
