#include "access/AccessController.h"
#include "test_support.h"

using namespace m130::access;

namespace {
UserManager makeUserStore()
{
    // Plain-text hasher + exact-match TOTP checker keep the test deterministic
    // without committing real credentials.
    UserManager um([](std::string_view pw, std::string_view) { return std::string(pw); },
                   [](std::string_view secret, std::string_view code) { return secret == code; });

    UserRecord alice;
    alice.user_id = "alice";
    alice.role = Role::Operator;
    alice.password_hash = "pw";
    um.upsertUser(alice);

    UserRecord rso;
    rso.user_id = "rso";
    rso.role = Role::RangeSafety;
    rso.password_hash = "pw";
    rso.totp_secret = "tkn";
    um.upsertUser(rso);

    return um;
}

AccessController makeController()
{
    return AccessController(makeUserStore(), SessionManager());
}
}  // namespace

// Password-only login path: no TOTP, one shot.
int passwordOnlyLogin()
{
    auto ctl = makeController();
    M130_REQUIRE_EQ(ctl.state(), AccessController::State::LoggedOut);
    M130_REQUIRE(!ctl.loggedIn());

    auto o = ctl.login("alice", "pw");
    M130_REQUIRE_EQ(o.result, LoginResult::Success);
    M130_REQUIRE(ctl.loggedIn());
    M130_REQUIRE_EQ(ctl.currentUser(), std::string("alice"));
    M130_REQUIRE_EQ(ctl.currentRole(), Role::Operator);
    M130_REQUIRE(!ctl.sessionId().empty());
    M130_REQUIRE_EQ(ctl.sessions().size(), std::size_t(1));
    return 0;
}

// Bad password: state stays LoggedOut, no session created, outcome captured.
int badPasswordStaysLoggedOut()
{
    auto ctl = makeController();
    auto o = ctl.login("alice", "wrong");
    M130_REQUIRE_EQ(o.result, LoginResult::BadPassword);
    M130_REQUIRE(!ctl.loggedIn());
    M130_REQUIRE_EQ(ctl.sessions().size(), std::size_t(0));
    M130_REQUIRE_EQ(ctl.lastOutcome().result, LoginResult::BadPassword);
    return 0;
}

// Unknown user: same behaviour as bad password from the caller's POV but
// with a UnknownUser result code.
int unknownUserStaysLoggedOut()
{
    auto ctl = makeController();
    auto o = ctl.login("ghost", "x");
    M130_REQUIRE_EQ(o.result, LoginResult::UnknownUser);
    M130_REQUIRE(!ctl.loggedIn());
    return 0;
}

// Two-phase TOTP login: password first, then TOTP.
int totpTwoPhaseLogin()
{
    auto ctl = makeController();

    auto phase1 = ctl.login("rso", "pw");
    M130_REQUIRE_EQ(phase1.result, LoginResult::RequiresTotp);
    M130_REQUIRE_EQ(ctl.state(), AccessController::State::AwaitingTotp);
    M130_REQUIRE(!ctl.loggedIn());

    auto phase2 = ctl.login("rso", "pw", "tkn");
    M130_REQUIRE_EQ(phase2.result, LoginResult::Success);
    M130_REQUIRE(ctl.loggedIn());
    M130_REQUIRE_EQ(ctl.currentRole(), Role::RangeSafety);
    return 0;
}

// Bad TOTP after good password: drops back to LoggedOut.
int badTotpResets()
{
    auto ctl = makeController();
    (void)ctl.login("rso", "pw");
    auto bad = ctl.login("rso", "pw", "nope");
    M130_REQUIRE_EQ(bad.result, LoginResult::BadTotp);
    M130_REQUIRE_EQ(ctl.state(), AccessController::State::LoggedOut);
    M130_REQUIRE(!ctl.loggedIn());
    return 0;
}

// If the second phase names a different user, the controller refuses to
// silently switch identities mid-flow — the operator must restart login.
int awaitingTotpRejectsUserSwitch()
{
    auto ctl = makeController();
    (void)ctl.login("rso", "pw");
    auto o = ctl.login("alice", "pw");
    M130_REQUIRE_EQ(o.result, LoginResult::UnknownUser);
    M130_REQUIRE(!ctl.loggedIn());
    return 0;
}

// Logout revokes the session and clears identity.
int logoutClearsIdentityAndRevokes()
{
    auto ctl = makeController();
    (void)ctl.login("alice", "pw");
    const auto sid = ctl.sessionId();
    M130_REQUIRE(!sid.empty());

    ctl.logout();
    M130_REQUIRE(!ctl.loggedIn());
    M130_REQUIRE_EQ(ctl.currentUser(), std::string(""));
    M130_REQUIRE_EQ(ctl.currentRole(), Role::None);
    M130_REQUIRE_EQ(ctl.sessions().state(sid), SessionState::Revoked);
    return 0;
}

// Logout is a no-op when not logged in.
int logoutWhileLoggedOutIsNoop()
{
    auto ctl = makeController();
    ctl.logout();
    M130_REQUIRE_EQ(ctl.state(), AccessController::State::LoggedOut);
    M130_REQUIRE_EQ(ctl.sessions().size(), std::size_t(0));
    return 0;
}

int run()
{
    M130_RUN(passwordOnlyLogin);
    M130_RUN(badPasswordStaysLoggedOut);
    M130_RUN(unknownUserStaysLoggedOut);
    M130_RUN(totpTwoPhaseLogin);
    M130_RUN(badTotpResets);
    M130_RUN(awaitingTotpRejectsUserSwitch);
    M130_RUN(logoutClearsIdentityAndRevokes);
    M130_RUN(logoutWhileLoggedOutIsNoop);
    return 0;
}

M130_TEST_MAIN()
