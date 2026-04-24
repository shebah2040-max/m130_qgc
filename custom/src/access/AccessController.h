#pragma once

#include <optional>
#include <string>
#include <string_view>

#include "Role.h"
#include "SessionManager.h"
#include "UserManager.h"

namespace m130::access {

/// Foundation access-control orchestrator (REQ-M130-GCS-ACC-001..004,
/// REQ-M130-GCS-SEC-004/005).
///
/// Owns a `UserManager` + `SessionManager` and exposes the single high-level
/// "log the operator in / out" state machine the UI binds to. It is the pure
/// C++ core behind the Qt-side `M130AccessContext` context property.
///
/// Intentionally kept free of Qt so it runs in `tests/core` without MOC.
///
/// State transitions:
///
///   LoggedOut ──login(user,pw[,totp])──▶ LoggedIn                (no TOTP)
///   LoggedOut ──login(user,pw)       ─▶ AwaitingTotp             (TOTP req.)
///   AwaitingTotp ──login(user,pw,totp) ─▶ LoggedIn                (good OTP)
///   LoggedIn  ──logout()─────────────▶ LoggedOut
class AccessController
{
public:
    enum class State : uint8_t
    {
        LoggedOut = 0,
        AwaitingTotp = 1,
        LoggedIn = 2,
    };

    AccessController();
    AccessController(UserManager users, SessionManager sessions);

    UserManager& users() noexcept { return _users; }

    SessionManager& sessions() noexcept { return _sessions; }

    const UserManager& users() const noexcept { return _users; }

    const SessionManager& sessions() const noexcept { return _sessions; }

    /// Attempt to log a user in. `totp` may be empty when the account has no
    /// TOTP secret or when resuming a prior `AwaitingTotp` state.
    LoginOutcome login(std::string_view user_id, std::string_view password, std::string_view totp = {});

    /// Revoke the current session and drop to `LoggedOut`. Safe to call from
    /// any state.
    void logout();

    /// Current high-level state of the controller.
    State state() const noexcept { return _state; }

    bool loggedIn() const noexcept { return _state == State::LoggedIn; }

    const std::string& currentUser() const noexcept { return _user; }

    Role currentRole() const noexcept { return _role; }

    const std::string& sessionId() const noexcept { return _session_id; }

    /// Returns the outcome of the most recent `login()` call for diagnostics
    /// / UI display. Cleared by `logout()`.
    const LoginOutcome& lastOutcome() const noexcept { return _last; }

private:
    UserManager _users;
    SessionManager _sessions;

    State _state = State::LoggedOut;
    std::string _user;
    Role _role = Role::None;
    std::string _session_id;
    std::string _pending_user;  ///< user awaiting TOTP, if any
    LoginOutcome _last;
};

}  // namespace m130::access
