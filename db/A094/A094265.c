/*
 * A094265  Largest number in n-th row of triangle A094263.
 * https://oeis.org/A094265
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, less
 * Formula:   a(n) = max_{1<=k<=n} (n^k mod k), the largest entry of row n of
 *            A094263 (T(n,k) = n^k mod k)
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A094265_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    unsigned __int128 r = 1 % m, x = b % m;
    while (e) {
        if (e & 1) r = (r * x) % m;
        x = (x * x) % m;
        e >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    unsigned __int128 best = 0;
    for (uint64_t k = 1; k <= (uint64_t)n; k++) {
        unsigned __int128 v = A094265_powmod((uint64_t)n, k, k);
        if (v > best) best = v;
    }
    return (seq_t)best;
}
