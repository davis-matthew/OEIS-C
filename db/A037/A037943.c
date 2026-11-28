/*
 * A037943  Smallest Fibonacci number that has n as a factor, divided by n.
 * https://oeis.org/A037943
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = F(k)/n for the least k >= 1 with n | F(k) (exact multi-limb F(k))
 * Range:     u8 n <= 13, u16 n <= 26, u32 n <= 29, u64 n <= 69, u128 n <= 133,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, prev = 0, cur = 1 % N, k = 1;
    while (cur % N) { uint64_t nx = (prev + cur) % N; prev = cur; cur = nx; k++; }
    bn f0 = {0}, f1 = {0}, q = {0}, d = {0};
    bn_set_u64(&f0, 0); bn_set_u64(&f1, 1);
    for (uint64_t i = 0; i < k; i++) { bn_add(&f0, &f0, &f1); bn t = f0; f0 = f1; f1 = t; }
    bn_set_u64(&d, N);
    bn_divmod(&q, NULL, &f0, &d);
    seq_t v = bn_to_seq(&q);
    bn_free(&f0); bn_free(&f1); bn_free(&q); bn_free(&d);
    return v;
}
