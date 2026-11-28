/*
 * A094112  Triangle read by rows: T(n,k) is the number of permutations p of
 *          [n] in which the length of the longest initial segment avoiding
 *          the 123-, the 132- and the 231-pattern is equal to k.
 * https://oeis.org/A094112
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(1,1) = 1; T(n,1) = 0, T(n,k) = n!/((k-2)! k) for 2 <= k < n, T(n,n) = n (exact)
 * Range:     u8 n <= 16, u16 n <= 37, u32 n <= 92, u64 n <= 211,
 *            u128 n <= 596, big any n
 * Validated: full, pass, 11325 terms through n = 11325 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, n = 1;
    while (n * (n + 1) / 2 < N) n++;
    uint64_t k = N - n * (n - 1) / 2;
    if (k == n) return (seq_t)n;
    if (k == 1) return 0;
    bn x = {0};
    bn_set_u64(&x, 1);
    for (uint64_t i = k - 1; i <= n; i++) bn_mul_u64(&x, i);     /* n!/(k-2)! */
    bn_divmod_u32(&x, (uint32_t)k);
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
