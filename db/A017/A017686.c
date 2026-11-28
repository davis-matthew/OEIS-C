/*
 * A017686  Denominator of sum of -11th powers of divisors of n.
 * https://oeis.org/A017686
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = denominator of sigma_11(n)/n^11 in lowest terms
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 7, u64 n <= 56, u128 n <= 1000,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

/* sigma_{-k}(n) = sigma_k(n) / n^k with k = 11; reduced exactly with
   multi-limb arithmetic, then folded into seq_t (exact mod 2^w). */
seq_t a(idx_t n)
{
    const uint64_t K = 11;
    uint64_t m = (uint64_t)n;
    bn s = {0}, nk = {0}, g = {0}, q = {0}, t = {0}, pk = {0};
    bn_set_u64(&s, 1);
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        bn_pow_u64(&pk, p, K);                 /* 1 + p^K + ... + p^(eK) */
        bn_set_u64(&t, 1);
        bn sum = {0};
        bn_set_u64(&sum, 1);
        for (uint64_t j = 1; j <= e; j++) { bn_mul(&t, &t, &pk); bn_add(&sum, &sum, &t); }
        bn_mul(&s, &s, &sum);
        bn_free(&sum);
    }
    bn_pow_u64(&nk, (uint64_t)n, K);
    bn_gcd(&g, &s, &nk);
    bn_divmod(&q, NULL, &nk, &g);
    seq_t v = bn_to_seq(&q);
    bn_free(&s); bn_free(&nk); bn_free(&g); bn_free(&q); bn_free(&t); bn_free(&pk);
    return v;
}
