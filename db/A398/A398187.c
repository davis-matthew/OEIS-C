/*
 * A398187  Triangle read by rows: T(n, k) = Sum_{j=0..n-k} ((n - k)! / j!) *
 *          n^j.
 * https://oeis.org/A398187
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(r,k) = s_m, m = r-k, with s_0 = 1, s_j = j*s_(j-1) + r^j (= Sum_{i<=j} (j!/i!) r^i);
 *            products and sums only (exact mod 2^w)
 * Range:     u8 n <= 9, u16 n <= 20, u32 n <= 54, u64 n <= 135, u128 n <= 377,
 *            big any n
 * Validated: full, pass, 10011 terms through n = 10010 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= (uint64_t)n) r++;
    uint64_t m = r - ((uint64_t)n - r * (r + 1) / 2);
    seq_t s = 1, rp = 1;
    for (uint64_t j = 1; j <= m; j++) { rp *= (seq_t)r; s = (seq_t)j * s + rp; }
    return s;
}
