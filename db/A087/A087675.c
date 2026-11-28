/*
 * A087675  Consider recurrence b(0) = (2n+1)/2, b(n) = b(0)*floor(b(n-1));
 *          sequence gives first integer reached.
 * https://oeis.org/A087675
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, look
 * Formula:   t = 2n+1, b = t/2; repeat b <- (t/2) floor(b) until b is an integer (exact)
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 32, u64 n <= 256, u128 n <= 2048,
 *            big any n
 * Validated: full, pass, 9999 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t t = 2 * (uint64_t)n + 1;
    bn num = {0};                               /* b = num / 2 */
    bn_set_u64(&num, t);
    while (bn_is_odd(&num)) { bn_shr(&num, 1); bn_mul_u64(&num, t); }
    bn_shr(&num, 1);
    seq_t r = bn_to_seq(&num);
    bn_free(&num);
    return r;
}
