#pragma once

#include <QObject>
#include <QString>

#include "AccessController.h"

namespace m130::access {

/// QML-facing thin wrapper around `AccessController`.
///
/// Exposes the controller as the `m130Access` context property so
/// `LoginScreen.qml` and `FlyViewCustomLayer.qml` can bind to `loggedIn` /
/// `userId` / `roleName` and call `login()` / `logout()` directly.
///
/// All state lives in the pure-C++ `AccessController`; this class translates
/// to/from Qt types and emits change signals so QML bindings update.
class M130AccessContext : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool loggedIn READ loggedIn NOTIFY stateChanged)
    Q_PROPERTY(bool awaitingTotp READ awaitingTotp NOTIFY stateChanged)
    Q_PROPERTY(QString userId READ userId NOTIFY stateChanged)
    Q_PROPERTY(QString roleName READ roleName NOTIFY stateChanged)
    Q_PROPERTY(QString lastMessage READ lastMessage NOTIFY stateChanged)

public:
    explicit M130AccessContext(QObject* parent = nullptr);

    /// Seeds the in-memory user store with a minimal Foundation roster so the
    /// UI can be demoed end-to-end. Replaced by a persistent store in Pillar 8.
    void seedFoundationUsers();

    AccessController& controller() noexcept { return _ctl; }

    const AccessController& controller() const noexcept { return _ctl; }

    bool loggedIn() const;
    bool awaitingTotp() const;
    QString userId() const;
    QString roleName() const;
    QString lastMessage() const;

    /// Returns true on full success (LoggedIn state reached). When the account
    /// requires TOTP and `totp` is empty, returns false but transitions to
    /// `awaitingTotp=true` — the UI then prompts for the code and calls
    /// `login()` again with the same user/password plus the TOTP.
    Q_INVOKABLE bool login(const QString& userId, const QString& password, const QString& totp = QString());

    Q_INVOKABLE void logout();

signals:
    void stateChanged();

private:
    AccessController _ctl;
};

}  // namespace m130::access
