/*
 * A049772  a(n) = Sum_{k=1..n} T(n,k), array T as in A049771.
 * https://oeis.org/A049772
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} ((k^4 mod n) + (n^4 mod k))
 * Range:     u8 n <= 21, u16 n <= 300, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static idx_t A049772_pow4mod(idx_t x, idx_t m)
{
    if (m <= 1) return 0;
    idx_t xm = x % m;
    idx_t x2 = (idx_t)(((unsigned __int128)xm * xm) % m);
    idx_t x4 = (idx_t)(((unsigned __int128)x2 * x2) % m);
    return x4;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    if (n < 1) return s;
    for (idx_t k = 1; k <= n; k++) {
        s += (seq_t)A049772_pow4mod(k, n);
        s += (seq_t)A049772_pow4mod(n, k);
    }
    return s;
}
