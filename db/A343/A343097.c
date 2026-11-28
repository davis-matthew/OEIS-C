/*
 * A343097  Array read by antidiagonals: T(n,k) is the number of k-colorings
 *          of an n X n grid, up to rotations and reflections.
 * https://oeis.org/A343097
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = (k^(n^2) + 2k^((n^2+3(n mod 2))/4) + k^((n^2+(n mod 2))/2) + 2k^(n(n+1)/2)
 *            + 2k^(n(n+(n mod 2))/2))/8 (exact)
 * Range:     u8 n <= 23, u16 n <= 31, u32 n <= 40, u64 n <= 60, u128 n <= 98,
 *            big any n
 * Validated: full, pass, 861 terms through n = 860 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* a(0) = 1, then antidiagonals m = 0, 1, ... listing T(m-k+1, k) for k = m+1 down to 0 (exact; 0^0 = 1) */
seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx;
    if (N == 0) return 1;
    uint64_t m = 0, cum = 1;
    while (cum + m + 2 <= N) { cum += m + 2; m++; }
    uint64_t k = m + 1 - (N - cum), n = m - k + 1;
    bn s = {0}, t = {0};
    bn_set_u64(&s, 0);
        bn_pow_u64(&t, k, n * n); bn_add(&s, &s, &t);
        bn_pow_u64(&t, k, (n * n + 3 * (n % 2)) / 4); bn_add(&s, &s, &t); bn_add(&s, &s, &t);
        bn_pow_u64(&t, k, (n * n + (n % 2)) / 2); bn_add(&s, &s, &t);
        bn_pow_u64(&t, k, n * (n + 1) / 2); bn_add(&s, &s, &t); bn_add(&s, &s, &t);
        bn_pow_u64(&t, k, n * (n + n % 2) / 2); bn_add(&s, &s, &t); bn_add(&s, &s, &t);
    bn_shr(&s, 3);
    seq_t v = bn_to_seq(&s);
    bn_free(&s); bn_free(&t);
    return v;
}
