/*
 * A379127  a(1) = 1; for n > 1, a(n) is the largest proper divisor d of 2n-1
 *          such that A048720(A065621(d),(2n-1)/d) is equal to 2n-1.
 * https://oeis.org/A379127
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A325567(2*n-1); search over divisors q of m=2n-1
 *            (smallest q>=2 first), d=m/q, accept if A048720(A065621(d),q) =
 *            m; a(1)=1
 * Range:     u8 n <= 1024, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A325567_rev(unsigned __int128 d)
{
    unsigned __int128 low = d & (~d + 1);
    return d ^ ((d - low) << 1);
}

static unsigned __int128 A325567_gf2(unsigned __int128 i, unsigned __int128 j)
{
    unsigned __int128 r = 0;
    while (j) {
        if (j & 1) r ^= i;
        i <<= 1;
        j >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    idx_t m = 2 * n - 1;
    idx_t q;
    if (m <= 1) return (seq_t)1;
    for (q = 3; q <= m; q += 2) {
        if (m % q) continue;
        idx_t d = m / q;
        if (A325567_gf2(A325567_rev((unsigned __int128)d), (unsigned __int128)q)
            == (unsigned __int128)m)
            return (seq_t)d;
    }
    return (seq_t)1;
}
