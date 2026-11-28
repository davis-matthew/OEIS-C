/*
 * A115314  a(n) = gcd(Lucas(n)+1, Fibonacci(n)-1).
 * https://oeis.org/A115314
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = gcd(L(n) + 1, F(n) - 1), Lucas and Fibonacci numbers (exact)
 * Range:     u8 n <= 24, u16 n <= 48, u32 n <= 92, u64 n <= 180,
 *            u128 n <= 368, big any n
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
    bn f0 = {0}, f1 = {0}, L = {0}, F = {0}, g = {0};
    bn_set_u64(&f0, 0); bn_set_u64(&f1, 1);
    for (uint64_t i = 0; i < (uint64_t)n; i++) { bn_add(&f0, &f0, &f1); bn t = f0; f0 = f1; f1 = t; }
    /* f0 = F(n), f1 = F(n+1); L(n) = 2 F(n+1) - F(n) */
    bn_add(&L, &f1, &f1); bn_sub(&L, &L, &f0); bn_add_u64(&L, 1);
    bn_copy(&F, &f0);
    if (bn_is_zero(&F)) { bn_copy(&g, &L); }                  /* F(0) - 1 = -1: gcd = 1 */
    else { bn_sub_u64(&F, 1); bn_gcd(&g, &L, &F); }
    if (bn_is_zero(&f0)) bn_set_u64(&g, 1);
    seq_t v = bn_to_seq(&g);
    bn_free(&f0); bn_free(&f1); bn_free(&L); bn_free(&F); bn_free(&g);
    return v;
}
