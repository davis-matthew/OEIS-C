/*
 * A214626  a(n) = (a(n-1) + a(n-3)) / gcd(a(n-1), a(n-3)) with a(0) = a(1) =
 *          1 and a(2) = 3.
 * https://oeis.org/A214626
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (a(n-1) + a(n-3))/gcd(a(n-1), a(n-3)), a(0..2) = 1, 1, 3 (exact)
 * Range:     u8 n <= 57, u16 n <= 80, u32 n <= 164, u64 n <= 292,
 *            u128 n <= 705, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* exact multi-limb recurrence a(n) = (a(n-1) + a(n-3)) / gcd(a(n-1), a(n-3)) */
seq_t a(idx_t n)
{
    static bn *w = NULL;                      /* sliding window a(at-2 .. at) */
    static uint64_t at = 0;
    static int started = 0;
    const int L = 3;
    static const uint64_t init[3] = {1, 1, 3};
    if (!started || (uint64_t)n < at) {
        if (!w) w = (bn *)calloc(L, sizeof(bn));
        for (int i = 0; i < L; i++) bn_set_u64(&w[i], init[i]);
        at = 2; started = 1;
    }
    if ((uint64_t)n < at) return (seq_t)init[(uint64_t)n - 0];
    while (at < (uint64_t)n) {
        bn s = {0}, g = {0}, q = {0};
        bn_add(&s, &w[L - 1], &w[0]);
        bn_gcd(&g, &w[L - 1], &w[0]);
        bn_divmod(&q, NULL, &s, &g);
        for (int i = 0; i + 1 < L; i++) bn_copy(&w[i], &w[i + 1]);
        bn_copy(&w[L - 1], &q);
        bn_free(&s); bn_free(&g); bn_free(&q);
        at++;
    }
    return bn_to_seq(&w[L - 1]);
}
