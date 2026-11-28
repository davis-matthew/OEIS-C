/*
 * A368301  Main diagonal of A365991: the n-th term in the trajectory of n
 *          under the A185452 map.
 * https://oeis.org/A368301
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A365991(n,n-1): apply f(x) = x/2 (x even), (5x+1)/2 (x
 *            odd) n-1 times starting from x = n.  Fixed widths keep the exact
 *            trajectory (128-bit, then bignum once it outgrows 124 bits)
 * Range:     u8 n <= 8, u16 n <= 28, u32 n <= 76, u64 n <= 172, u128 n <= 432,
 *            big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#ifdef __cplusplus
seq_t a(idx_t n)
{
    seq_t val = (seq_t)n;
    idx_t k = (n > 0) ? n - 1 : 0;
    while (k > 0) {
        if ((val & 1) != 0) val = (5 * val + 1) / 2;
        else val = val / 2;
        k--;
    }
    return val;
}
#else
#include "../utils/bignum.h"

static void A368301_inc(bn *b)
{
    for (int i = 0; i < b->n; i++) if (++b->d[i]) return;
    bn_reserve(b, b->n + 1);
    b->d[b->n++] = 1;
}

seq_t a(idx_t n)
{
    unsigned __int128 x = (unsigned __int128)n;
    idx_t k = (n > 0) ? n - 1 : 0;
    for (; k > 0 && (x >> 124) == 0; k--) x = (x & 1) ? (5 * x + 1) / 2 : x / 2;
    if (k == 0) return (seq_t)x;
    bn b = {0};
    bn_set_u128(&b, x);
    for (; k > 0; k--) {
        if (b.d[0] & 1) { bn_mul_u32(&b, 5); bn_shr(&b, 1); A368301_inc(&b); }   /* (5x+1)/2 = floor(5x/2) + 1 */
        else bn_shr(&b, 1);
    }
    seq_t res = bn_to_seq(&b);
    bn_free(&b);
    return res;
}
#endif
