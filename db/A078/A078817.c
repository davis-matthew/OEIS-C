/*
 * A078817  Table by antidiagonals giving variants on Catalan sequence:
 *          T(n,k)=C(2n,n)*C(2k,k)*(2k+1)/(n+k+1).
 * https://oeis.org/A078817
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = C(2n,n) C(2k,k) (2k+1)/(n+k+1); antidiagonal s lists T(i, s-i),
 *            i = 0..s (exact)
 * Range:     u8 n <= 14, u16 n <= 44, u32 n <= 152, u64 n <= 594,
 *            u128 n <= 2210, big any n
 * Validated: full, pass, 11325 terms through n = 11324 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static void cbin(bn *x, uint64_t m)            /* C(2m, m) */
{
    bn_set_u64(x, 1);
    for (uint64_t i = 1; i <= m; i++) { bn_mul_u64(x, m + i); bn_divmod_u32(x, (uint32_t)i); }
}

seq_t a(idx_t idx)
{
    uint64_t N = (uint64_t)idx, s = 0;
    while ((s + 1) * (s + 2) / 2 <= N) s++;
    uint64_t r = N - s * (s + 1) / 2, c = s - r;
    bn x = {0}, y = {0}, d = {0}, q = {0};
    cbin(&x, r); cbin(&y, c);
    bn_mul(&x, &x, &y);
    bn_mul_u64(&x, 2 * c + 1);
    bn_set_u64(&d, r + c + 1);
    bn_divmod(&q, NULL, &x, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&x); bn_free(&y); bn_free(&d); bn_free(&q);
    return v;
}
