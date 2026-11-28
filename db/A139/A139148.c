/*
 * A139148  Smallest positive integer of the form (m!+n)/n.
 * https://oeis.org/A139148
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (m! + n)/n, m = least with n | m! (exact)
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 16, u64 n <= 22, u128 n <= 36,
 *            big any n
 * Validated: full, pass, 456 terms through n = 456 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, m = 1, r = 1 % N;
    while (r) { m++; r = (unsigned __int128)r * m % N; }
    bn f = {0};
    bn_set_u64(&f, 1);
    for (uint64_t i = 2; i <= m; i++) bn_mul_u64(&f, i);
    bn_add_u64(&f, N);
    bn d = {0}, q = {0};
    bn_set_u64(&d, N);
    bn_divmod(&q, NULL, &f, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&f); bn_free(&d); bn_free(&q);
    return v;
}
