#include "AccessController.h"

#include <utility>

namespace m130::access {

AccessController::AccessController() = default;

AccessController::AccessController(UserManager users, SessionManager sessions)
    : _users(std::move(users)), _sessions(std::move(sessions))
{}

LoginOutcome AccessController::login(std::string_view user_id, std::string_view password, std::string_view totp)
{
    const std::string uid(user_id);

    // An in-flight TOTP step must be completed with the same user.
    if (_state == State::AwaitingTotp && uid != _pending_user) {
        _last = {LoginResult::UnknownUser, "totp expected for a different user"};
        return _last;
    }

    const auto outcome = _users.attemptPassword(uid, password);
    _last = outcome;

    if (outcome.result != LoginResult::Success && outcome.result != LoginResult::RequiresTotp) {
        _state = State::LoggedOut;
        _pending_user.clear();
        return outcome;
    }

    // TOTP required — wait for the follow-up call that carries the code.
    if (outcome.result == LoginResult::RequiresTotp && totp.empty()) {
        _state = State::AwaitingTotp;
        _pending_user = uid;
        return outcome;
    }

    // TOTP required and supplied — verify now.
    if (outcome.result == LoginResult::RequiresTotp) {
        if (!_users.verifyTotp(uid, totp)) {
            _state = State::LoggedOut;
            _pending_user.clear();
            _last = {LoginResult::BadTotp, "totp verification failed"};
            return _last;
        }
    }

    // Success path — create a session.
    const auto rec = _users.find(uid);
    const Role role = rec ? rec->role : Role::None;
    _session_id = _sessions.create(uid, role);
    _user = uid;
    _role = role;
    _state = State::LoggedIn;
    _pending_user.clear();
    _last = {LoginResult::Success, ""};
    return _last;
}

void AccessController::logout()
{
    if (!_session_id.empty()) {
        _sessions.revoke(_session_id);
    }
    _session_id.clear();
    _user.clear();
    _role = Role::None;
    _state = State::LoggedOut;
    _pending_user.clear();
    _last = {};
}

}  // namespace m130::access
