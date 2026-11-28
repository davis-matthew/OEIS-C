/*
 * A214652  a(n) = (a(n-1) + a(n-4))/gcd(a(n-1), a(n-4)) with a(1) = a(2) =
 *          a(3) = a(4) = 1.
 * https://oeis.org/A214652
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (a(n-1) + a(n-4))/gcd(a(n-1), a(n-4)), a(1..4) = 1 (exact)
 * Range:     u8 n <= 32, u16 n <= 66, u32 n <= 151, u64 n <= 320,
 *            u128 n <= 726, big any n
 * Validated: full, pass, 1004 terms through n = 1004 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* exact multi-limb recurrence a(n) = (a(n-1) + a(n-4)) / gcd(a(n-1), a(n-4)) */
seq_t a(idx_t n)
{
    static bn *w = NULL;                      /* sliding window a(at-3 .. at) */
    static uint64_t at = 0;
    static int started = 0;
    const int L = 4;
    static const uint64_t init[4] = {1, 1, 1, 1};
    if (!started || (uint64_t)n < at) {
        if (!w) w = (bn *)calloc(L, sizeof(bn));
        for (int i = 0; i < L; i++) bn_set_u64(&w[i], init[i]);
        at = 4; started = 1;
    }
    if ((uint64_t)n < at) return (seq_t)init[(uint64_t)n - 1];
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
