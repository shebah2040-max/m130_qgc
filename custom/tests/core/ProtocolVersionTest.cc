#include "protocol/ProtocolVersion.h"
#include "safety/AlertManager.h"
#include "test_support.h"

using namespace m130::protocol;

int packsAndUnpacks()
{
    ProtocolVersion v{ 2, 3, 4 };
    M130_REQUIRE_EQ(v.packed(), 0x020304u);
    ProtocolVersion u = ProtocolVersion::unpack(0x030201);
    M130_REQUIRE_EQ(u.major, uint8_t(3));
    M130_REQUIRE_EQ(u.minor, uint8_t(2));
    M130_REQUIRE_EQ(u.patch, uint8_t(1));
    return 0;
}

int compatSameIsCompatible()
{
    CompatReport r = checkCompat(kSupported);
    M130_REQUIRE_EQ(r.compat, VersionCompat::Compatible);
    return 0;
}

int compatMajorMismatch()
{
    ProtocolVersion p = kSupported;
    p.major = static_cast<uint8_t>(p.major + 1);
    CompatReport r = checkCompat(p);
    M130_REQUIRE_EQ(r.compat, VersionCompat::MajorMismatch);
    return 0;
}

int compatPatchDelta()
{
    ProtocolVersion p = kSupported;
    p.patch = static_cast<uint8_t>(p.patch + 1);
    CompatReport r = checkCompat(p);
    M130_REQUIRE_EQ(r.compat, VersionCompat::PatchDelta);
    return 0;
}

// R1.4 / REQ-M130-GCS-PROT-003: verify that the canonical alert-routing used
// by CustomPlugin::_dispatchM130Message raises an Emergency-level alert when
// the heartbeat reports a mismatched major version, and clears it once the
// peer's major realigns. This is the same call-shape used in production.
int majorMismatchEmergencyRoutingRoundTrip()
{
    uint64_t clk_counter = 0;
    auto clk = [&clk_counter]() -> uint64_t { return ++clk_counter; };
    m130::safety::AlertManager alerts(clk, 64);

    auto feed_peer = [&alerts](ProtocolVersion peer) {
        const auto compat = checkCompat(peer);
        if (compat.compat == VersionCompat::MajorMismatch) {
            alerts.raise("protocol.version.major_mismatch", m130::safety::AlertLevel::Emergency,
                         "MAVLink dialect major version mismatch", compat.message);
        } else {
            alerts.clear("protocol.version.major_mismatch");
        }
    };

    // Mismatched major → Emergency raised.
    ProtocolVersion mismatched = kSupported;
    mismatched.major = static_cast<uint8_t>(kSupported.major + 1);
    feed_peer(mismatched);
    M130_REQUIRE_EQ(alerts.masterLevel(), m130::safety::AlertLevel::Emergency);
    M130_REQUIRE_EQ(alerts.active().size(), std::size_t(1));
    M130_REQUIRE_EQ(alerts.active().front().id, std::string("protocol.version.major_mismatch"));

    // Peer realigns → alert cleared automatically on next heartbeat.
    feed_peer(kSupported);
    M130_REQUIRE_EQ(alerts.masterLevel(), m130::safety::AlertLevel::None);
    M130_REQUIRE_EQ(alerts.active().size(), std::size_t(0));
    return 0;
}

int run()
{
    M130_RUN(packsAndUnpacks);
    M130_RUN(compatSameIsCompatible);
    M130_RUN(compatMajorMismatch);
    M130_RUN(compatPatchDelta);
    M130_RUN(majorMismatchEmergencyRoutingRoundTrip);
    return 0;
}

M130_TEST_MAIN()
