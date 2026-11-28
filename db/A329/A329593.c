/*
 * A329593  a(n) = (2^(A003558(n)) - A332433(n))/(2*n+1), for n >= 0.
 * https://oeis.org/A329593
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = (2^s - e)/(2n+1), s = least with 2^s == +-1 (mod 2n+1) (s = 1 for n = 1),
 *            e = 1 if 2^s == 1, else -1 (exact)
 * Range:     u8 n <= 13, u16 n <= 22, u32 n <= 38, u64 n <= 73, u128 n <= 145,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, m = 2 * N + 1, s = 1, r = 2 % m;
    if (N == 0) return 1;
    while (r != 1 && r != m - 1) { r = r * 2 % m; s++; }
    bn x = {0};
    bn_pow_u64(&x, 2, s);
    if (r == 1) bn_sub_u64(&x, 1); else bn_add_u64(&x, 1);
    bn_divmod_u32(&x, (uint32_t)m);
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
