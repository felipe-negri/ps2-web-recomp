#include "kernel.hpp"
#include "ps2/generated.hpp"
#include "ps2/system.hpp"

#include <cstdint>
#include <cstdio>

// Games time their frames by zeroing COP0 Count and reading it back (Bully's CTimer does this
// every frame); an ignored write leaves Count absolute and the frame time pinned at its clamp.
int main() {
    int failures = 0;
    const auto check = [&](bool ok, const char *message) {
        if (!ok) {
            std::fprintf(stderr, "FAIL: %s\n", message);
            ++failures;
        }
    };
    ps2::kernel::reset();
    ps2::Cpu &c = ps2::g_cpu;
    ps2::mtc0(c, 9, 0);
    check(ps2::mfc0(c, 9, 0) == 0, "Count reads back the zero just written");
    ps2::mtc0(c, 9, 12345);
    check(ps2::mfc0(c, 9, 0) == 12345, "Count reads back an arbitrary value just written");
    ps2::mtc0(c, 9, 0xFFFFFFF0u);
    check(ps2::mfc0(c, 9, 0) == 0xFFFFFFF0u, "Count write survives the wrap of the offset");
    if (failures == 0) std::puts("cop0_count: ok");
    return failures ? 1 : 0;
}
