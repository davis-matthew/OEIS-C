/*
 * A368228  Main diagonal of A368227: the n-th term in the trajectory of n
 *          under the A006369 map.
 * https://oeis.org/A368228
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A368227(n,n): start x = n and apply the A006369 map n
 *            times; A006369: 3q -> 2q, 3q+1 -> 4q+1, 3q+2 -> 4q+3.  Fixed widths keep
 *            the exact trajectory (128-bit, then bignum once it outgrows 124 bits)
 * Range:     u8 n <= 16, u16 n <= 76, u32 n <= 174, u64 n <= 417,
 *            u128 n <= 1115, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#ifdef __cplusplus
seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    for (idx_t i = 0; i < n; i++) {
        seq_t q = x / 3;
        seq_t r = x - q * 3;
        if (r == 0) x = q * 2;
        else if (r == 1) x = q * 4 + 1;
        else x = q * 4 + 3;
    }
    return x;
}
#else
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    unsigned __int128 x = (unsigned __int128)n;
    idx_t i = 0;
    for (; i < n && (x >> 124) == 0; i++) {
        unsigned __int128 q = x / 3, r = x - q * 3;
        x = r == 0 ? 2 * q : 4 * q + (r == 1 ? 1 : 3);
    }
    if (i == n) return (seq_t)x;
    bn b = {0};
    bn_set_u128(&b, x);
    for (; i < n; i++) {
        uint32_t r = bn_divmod_u32(&b, 3);
        bn_mul_u32(&b, r == 0 ? 2 : 4);
        uint64_t c = r == 0 ? 0 : (r == 1 ? 1 : 3);   /* low two bits of b are 0 here */
        if (c) b.d[0] |= (uint32_t)c;
    }
    seq_t res = bn_to_seq(&b);
    bn_free(&b);
    return res;
}
#endif
