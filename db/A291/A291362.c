/*
 * A291362  The arithmetic function u(n,2,7).
 * https://oeis.org/A291362
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min over d | n of (7 ceil(2/d) - 6) d
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-24)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* u(n, m, h) = min over d | n of (h ceil(m/d) - h + 1) d, here m = 2, h = 7
   (the entry's programs). The old code used a case analysis that was wrong
   for squares of primes and other n, e.g. a(121) = 8. */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, d, best = 0;
    const uint64_t m = 2, h = 7;
    for (d = 1; d * d <= N; d++) {
        if (N % d) continue;
        uint64_t ds[2] = {d, N / d};
        int t;
        for (t = 0; t < 2; t++) {
            uint64_t e = ds[t], v = (h * ((m + e - 1) / e) - h + 1) * e;
            if (best == 0 || v < best) best = v;
        }
    }
    return (seq_t)best;
}
