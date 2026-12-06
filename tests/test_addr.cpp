// Which addresses count as plausible game pointers: up to the top of this process's user space, so
// a large-address-aware exe (the 4 GB patch, with or without .mem4gb) is read above 2 GB too.
#include "check.h"
#include "addr_range.h"

TEST(addr_bound_unpatched_exe_unchanged)
{
    // Without the large-address flag Windows reports 0x7FFEFFFF: the old fixed cap exactly.
    CHECK_EQ(addr::upperBound(0x7FFEFFFFu), (uint64_t)0x7FF00000u);
}

TEST(addr_bound_large_address_aware)
{
    CHECK_EQ(addr::upperBound(0xFFFEFFFFu), (uint64_t)0xFFF00000u);   // 4 GB patch on 64-bit Windows
    CHECK_EQ(addr::upperBound(0xBFFEFFFFu), (uint64_t)0xBFF00000u);   // 32-bit Windows booted with /3GB
}

TEST(addr_bound_falls_back_when_unknown)
{
    CHECK_EQ(addr::upperBound(0), (uint64_t)0x7FF00000u);
    CHECK_EQ(addr::upperBound(0x00400000u), (uint64_t)0x7FF00000u);
}

TEST(addr_plausible_high_pointer_only_when_large_address_aware)
{
    const uint64_t laa = addr::upperBound(0xFFFEFFFFu), plain = addr::upperBound(0x7FFEFFFFu);
    CHECK(addr::plausible(0xF3126E00u, laa));     // where .mem4gb put DirectDraw on 2026-12-06
    CHECK(!addr::plausible(0xF3126E00u, plain));
    CHECK(addr::plausible(0x3EE15E98u, laa));
    CHECK(addr::plausible(0x3EE15E98u, plain));
}

TEST(addr_plausible_edges)
{
    const uint64_t laa = addr::upperBound(0xFFFEFFFFu);
    CHECK(!addr::plausible(0, laa));
    CHECK(!addr::plausible(0xFFFFu, laa));
    CHECK(addr::plausible(0x10000u, laa));
    CHECK(addr::plausible(0xFFEFFFFFu, laa));
    CHECK(!addr::plausible(0xFFF00000u, laa));
    CHECK(!addr::plausible(0xFFFFFFFFu, laa));
}
