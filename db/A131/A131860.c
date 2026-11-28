/*
 * A131860  Numbers m such that z(m)=(1,1) with z as defined in A131851.
 * https://oeis.org/A131860
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with Re z(m)=1 and Im z(m)=1, where Re z(m) =
 *            #bits at positions 0 mod 4 - #bits at 2 mod 4, Im z(m) = #bits
 *            at 1 mod 4 - #bits at 3 mod 4; found by a linear search
 * Range:     u8 n <= 16, u16 n <= 3136, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A131860_pc(uint64_t x)
{
    int c = 0;
    while (x) { x &= x - 1; ++c; }
    return c;
}

seq_t a(idx_t n)
{
    static idx_t last_n = 0;
    static uint64_t last_m = 0;
    uint64_t m;
    idx_t cnt;
    if (last_n != 0 && n >= last_n) {
        m = last_m;
        cnt = last_n;
        n = n - last_n;
        /* continue search after last_m */
        while (n > 0) {
            ++m;
            int re = A131860_pc(m & 0x1111111111111111ULL) - A131860_pc(m & 0x4444444444444444ULL);
            int im = A131860_pc(m & 0x2222222222222222ULL) - A131860_pc(m & 0x8888888888888888ULL);
            if (re == 1 && im == 1) { --n; ++cnt; }
        }
        last_n = cnt;
        last_m = m;
        return (seq_t)m;
    }
    m = 0;
    cnt = 0;
    while (cnt < n) {
        ++m;
        int re = A131860_pc(m & 0x1111111111111111ULL) - A131860_pc(m & 0x4444444444444444ULL);
        int im = A131860_pc(m & 0x2222222222222222ULL) - A131860_pc(m & 0x8888888888888888ULL);
        if (re == 1 && im == 1) ++cnt;
    }
    last_n = cnt;
    last_m = m;
    return (seq_t)m;
}
