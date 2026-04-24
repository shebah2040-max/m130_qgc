#include "M130AccessContext.h"

namespace m130::access {

M130AccessContext::M130AccessContext(QObject* parent) : QObject(parent) {}

void M130AccessContext::seedFoundationUsers()
{
    // Foundation roster — replaced by a persistent encrypted store in
    // Pillar 8 (REQ-M130-GCS-SEC-003). Passwords here are placeholders and
    // must never ship in a production binary.
    auto add = [this](const char* id, const char* pw, Role role) {
        UserRecord r;
        r.user_id = id;
        r.display_name = id;
        r.role = role;
        r.salt = std::string("m130-") + id;
        _ctl.users().upsertUser(r, /*overwrite=*/true);
        _ctl.users().setPassword(id, pw);
    };
    add("observer", "m130-observer", Role::Observer);
    add("operator", "m130-operator", Role::Operator);
    add("flight_director", "m130-fd", Role::FlightDirector);
    add("safety_officer", "m130-so", Role::SafetyOfficer);
    add("range_safety", "m130-rso", Role::RangeSafety);
    add("admin", "m130-admin", Role::Admin);
}

bool M130AccessContext::loggedIn() const
{
    return _ctl.loggedIn();
}

bool M130AccessContext::awaitingTotp() const
{
    return _ctl.state() == AccessController::State::AwaitingTotp;
}

QString M130AccessContext::userId() const
{
    return QString::fromStdString(_ctl.currentUser());
}

QString M130AccessContext::roleName() const
{
    const auto sv = toString(_ctl.currentRole());
    return QString::fromUtf8(sv.data(), static_cast<qsizetype>(sv.size()));
}

QString M130AccessContext::lastMessage() const
{
    return QString::fromStdString(_ctl.lastOutcome().detail);
}

bool M130AccessContext::login(const QString& userId_, const QString& password, const QString& totp)
{
    const auto uid = userId_.toStdString();
    const auto pw = password.toStdString();
    const auto tkn = totp.toStdString();
    _ctl.login(uid, pw, tkn);
    emit stateChanged();
    return _ctl.loggedIn();
}

void M130AccessContext::logout()
{
    _ctl.logout();
    emit stateChanged();
}

}  // namespace m130::access
