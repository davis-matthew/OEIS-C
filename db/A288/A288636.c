/*
 * A288636  Height of power-tower factorization of n. Row lengths of A278028.
 * https://oeis.org/A288636
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; for n > 1 write n = b^e with b not a perfect power
 *            (e the largest exponent); a(n) = 1 if e = 1, else 1 + a(e)
 * Range:     u8 n <= 65536, u16 n <= 65536, u32 n <= 65536, u64 n <= 65536,
 *            u128 n <= 65536, big any n
 * Validated: full, pass, 65536 terms through n = 65536 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* n = b^e with b not a perfect power and e maximal (unique); the tower is
   b^(tower of e), so a(n) = 1 + a(e) for e > 1, a(n) = 1 if n is not a
   perfect power, a(1) = 0. (Taking the best over every b^e, as the old code
   did, counted 4096 = 8^4 as height 1 + a(4) = 3; the tower is 2^12, height
   2.) */

/* r with r^e == n, or 0 */
static uint64_t A288636_root(uint64_t n, unsigned e)
{
    uint64_t lo = 1, hi = 1;
    while (hi <= n) {           /* bracket: hi^e > n */
        unsigned __int128 v = 1;
        unsigned i;
        for (i = 0; i < e && v <= n; i++) v *= hi;
        if (v > n) break;
        hi *= 2;
    }
    while (lo + 1 < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        unsigned __int128 v = 1;
        unsigned i;
        for (i = 0; i < e && v <= n; i++) v *= mid;
        if (v <= n) lo = mid; else hi = mid;
    }
    {
        unsigned __int128 v = 1;
        unsigned i;
        for (i = 0; i < e; i++) v *= lo;
        return v == n ? lo : 0;
    }
}

static unsigned A288636_h(uint64_t n)
{
    unsigned e;
    if (n <= 1) return 0;
    for (e = 63; e >= 2; e--)            /* largest e first */
        if (A288636_root(n, e) >= 2)
            return 1 + A288636_h(e);
    return 1;
}

seq_t a(idx_t n)
{
    return (seq_t)A288636_h((uint64_t)n);
}
