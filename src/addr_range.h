// The range of addresses bfvplus accepts as game pointers before an SEH-guarded read. Platform-independent
// (no windows.h) so tests/run.sh checks it; seh_read.cpp feeds it the process's real limit.
//
// The top comes from Windows (SYSTEM_INFO::lpMaximumApplicationAddress), rounded down to a 1 MB boundary:
//   0x7FFEFFFF (a plain exe)                        -> 0x7FF00000, the fixed cap bfvplus always used
//   0xFFFEFFFF (large-address-aware, 64-bit Windows) -> 0xFFF00000
//   0xBFFEFFFF (large-address-aware, /3GB)           -> 0xBFF00000
// A large-address-aware BfVietnam.exe (the 4 GB patch) can put objects above 2 GB, and one with .mem4gb
// puts most memory that the game itself does not allocate there (DirectInput, DirectDraw), so a fixed
// 2 GB cap silently skipped the mouse hooks and every read of such an object.
#pragma once
#include <cstdint>

namespace addr {

inline uint64_t upperBound(uint64_t maxApplicationAddress)
{
    const uint64_t plain = 0x7FF00000u;
    if (maxApplicationAddress < 0x7FFEFFFFu || maxApplicationAddress > 0xFFFFFFFFu) return plain;   // unknown: the old cap
    return (maxApplicationAddress + 1) & ~(uint64_t)0xFFFFF;
}

inline bool plausible(uint64_t p, uint64_t upper) { return p >= 0x00010000u && p < upper; }

}  // namespace addr
