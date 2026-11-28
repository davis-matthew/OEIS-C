/*
 * A383850  Fixed points of A383848 and A383849.
 * https://oeis.org/A383850
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k >= 0 such that rotating binary k left by
 *            popcount(k) (within its bit length) gives k; this is the common
 *            fixed-point set of A383848 and A383849. Computed by incremental
 *            search
 * Range:     u8 n <= 13, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A383850_fixed(uint64_t n) {
    if (n == 0) return 1;
    uint64_t t = n;
    unsigned ones = 0, L = 0;
    while (t) { ones += (unsigned)(t & 1); t >>= 1; ++L; }
    unsigned s = ones % L;
    if (s == 0) return 1;
    uint64_t mask = (L == 64) ? ~(uint64_t)0 : (((uint64_t)1 << L) - 1);
    uint64_t r = ((n << s) | (n >> (L - s))) & mask;
    return r == n;
}

seq_t a(idx_t n) {
    static uint64_t cache[4096];
    static uint64_t count = 0;
    static uint64_t next = 0;
    if (n < 1) return 0;
    while (count < n && count < 4096) {
        if (A383850_fixed(next)) cache[count++] = next;
        ++next;
    }
    if (n > 4096) return 0;
    return (seq_t)cache[n - 1];
}
