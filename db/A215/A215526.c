/*
 * A215526  a(0)=a(1)=1, a(n) = a(n-2) + a(a(n-1) mod n).
 * https://oeis.org/A215526
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(0) = a(1) = 1, a(n) = a(n-2) + a(a(n-1) mod n) (exact)
 * Range:     u8 n <= 30, u16 n <= 84, u32 n <= 308, u64 n <= 1153,
 *            u128 n <= 4636, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    static bn *A = NULL;
    static uint64_t cnt = 0, cap = 0;
    if (!A) { cap = 1024; A = (bn *)calloc(cap, sizeof(bn)); bn_set_u64(&A[0], 1); bn_set_u64(&A[1], 1); cnt = 2; }
    while (cnt <= (uint64_t)n) {
        if (cnt == cap) { A = (bn *)realloc(A, 2 * cap * sizeof(bn)); for (uint64_t i = cap; i < 2 * cap; i++) { bn z = {0}; A[i] = z; } cap *= 2; }
        uint64_t m = cnt, j;
        bn r = {0}, D = {0};
        bn_set_u64(&D, m);
        bn_divmod(NULL, &r, &A[m - 1], &D);
        j = bn_low_u64(&r);
        bn_add(&A[m], &A[m - 2], &A[j]);
        bn_free(&r); bn_free(&D);
        cnt++;
    }
    return bn_to_seq(&A[n]);
}
