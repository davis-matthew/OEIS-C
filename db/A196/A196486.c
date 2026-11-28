/*
 * A196486  Irregular triangle 3^n-2^m.
 * https://oeis.org/A196486
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   row r >= 1: 3^r - 2^k for k = 1..floor(log2(3^r)) (= bit length of 3^r minus 1)
 * Range:     u8 n <= 21, u16 n <= 82, u32 n <= 323, u64 n <= 1280,
 *            u128 n <= 5096, big any n
 * Validated: full, pass, 7954 terms through n = 7954 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* row lengths from the exact bit length of 3^r; the term by products only */
seq_t a(idx_t n)
{
    uint64_t r = 0, cum = 0, len = 0;
    bn p = {0};
    bn_set_u64(&p, 1);
    for (;;) {
        r++;
        bn_mul_u32(&p, 3);
        len = (uint64_t)bn_bits(&p) - 1;
        if (cum + len >= (uint64_t)n) break;
        cum += len;
    }
    bn_free(&p);
    uint64_t k = (uint64_t)n - cum;
    seq_t v3 = 1, v2 = 1;
    for (uint64_t i = 0; i < r; i++) v3 *= (seq_t)3;
    for (uint64_t i = 0; i < k; i++) v2 *= (seq_t)2;
    return v3 - v2;
}
