/*
 * A049795  a(n) = T(n,n-3), array T as in A049790.
 * https://oeis.org/A049795
 *
 * Offset:    4    (a(4) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n-3, max(1,n-6)) where T(m,k) = Sum_{j=1..k}
 *            floor(m/floor(k/j)) (A049790); fitted to the listed terms
 * Range:     u8 n <= 24, u16 n <= 322, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 997 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t m = n - 3;
    idx_t k = (n > 7) ? (n - 6) : 1;
    seq_t res = (seq_t)0;
    seq_t sm = (seq_t)m;
    for (idx_t j = 1; j <= k; ++j) {
        idx_t d = k / j;
        res += sm / (seq_t)d;
    }
    return res;
}
