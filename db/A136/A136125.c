/*
 * A136125  Triangle read by rows: T(n,k) is the number of permutations of
 *          {1,2,...,n} in which the size of the last cycle is k (the cycles
 *          are ordered by increasing smallest elements; 1 <= k <=n).
 * https://oeis.org/A136125
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = n!/(k(k+1)) for k < n, T(n,n) = (n-1)! (exact)
 * Range:     u8 n <= 15, u16 n <= 36, u32 n <= 91, u64 n <= 210,
 *            u128 n <= 595, big any n
 * Validated: full, pass, 10011 terms through n = 10011 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static void binom(bn *x, uint64_t m, uint64_t k)
{
    if (k > m) { bn_set_u64(x, 0); return; }
    if (k > m - k) k = m - k;
    bn_set_u64(x, 1);
    for (uint64_t i = 1; i <= k; i++) { bn_mul_u64(x, m - k + i); bn_divmod_u32(x, (uint32_t)i); }
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t k = N - n * (n - 1) / 2;              /* row n >= 1, k = 1..n */
    bn x = {0};
    bn_set_u64(&x, 1);
    for (uint64_t i = 2; i <= (k == n ? n - 1 : n); i++) bn_mul_u64(&x, i);
    if (k < n) bn_divmod_u32(&x, (uint32_t)(k * (k + 1)));
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
