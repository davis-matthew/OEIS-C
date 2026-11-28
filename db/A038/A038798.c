/*
 * A038798  T(2n+5,n), array T as in A038792.
 * https://oeis.org/A038798
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{s=0..n} C(2n+5-s, s) (= T(n+6,n+1) in A038792, via
 *            T(i,j)=Sum_{s=0..min(i,j)-1} C(i+j-2-s,s))
 * Range:     u8 n <= 3, u16 n <= 8, u32 n <= 19, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A038798_binom(idx_t m, idx_t k)
{
    if (k > m) return 0;
    if (k > m - k) k = m - k;
    seq_t r = 1;
    for (idx_t i = 1; i <= k; ++i) {
        r = r * (seq_t)(m - k + i);
        r = r / (seq_t)i;
    }
    return r;
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t s = 0; s <= n; ++s) {
        sum = sum + A038798_binom(2 * n + 5 - s, s);
    }
    return sum;
}
