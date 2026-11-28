/*
 * A266283  Binary representation of the n-th iteration of the "Rule 13"
 *          elementary cellular automaton starting with a single ON (black)
 *          cell.
 * https://oeis.org/A266283
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   even n: (100 10^n - 1)/99; odd n: (10^(2n+1) - (10^(n+3) - 1)/11 - 1)/9 (exact)
 * Range:     u8 n <= 2, u16 n <= 2, u32 n <= 4, u64 n <= 10, u128 n <= 20,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 999 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    bn x = {0}, y = {0};
    if (N % 2 == 0) {
        bn_pow_u64(&x, 10, N + 2); bn_sub_u64(&x, 1); bn_divmod_u32(&x, 99);
    } else {
        bn_pow_u64(&x, 10, 2 * N + 1);
        bn_pow_u64(&y, 10, N + 3); bn_sub_u64(&y, 1); bn_divmod_u32(&y, 11);
        bn_sub(&x, &x, &y); bn_sub_u64(&x, 1); bn_divmod_u32(&x, 9);
    }
    seq_t v = bn_to_seq(&x);
    bn_free(&x); bn_free(&y);
    return v;
}
