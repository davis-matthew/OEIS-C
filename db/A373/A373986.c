/*
 * A373986  Numerator of A373158(n) / A108951(n), where A108951 is fully
 *          multiplicative and A373158 is fully additive with a(p) = p# for
 *          prime p, where x# is the primorial A034386(x).
 * https://oeis.org/A373986
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = S / gcd(S, P), S = A373158(n) = Sum e*p#, P = A108951(n) = Prod (p#)^e; S is a
 *            bignum and gcd(S, P) = Prod_q q^min(v_q(S), Sum_{p>=q, p|n} e_p)
 * Range:     u8 n <= 21, u16 n <= 33, u32 n <= 61, u64 n <= 117,
 *            u128 n <= 205, big any n
 * Validated: full, pass, 4096 terms through n = 4096 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m == 1) return 0;
    uint64_t pp[64]; unsigned pe[64]; int c = 0;
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        unsigned e = 0;
        while (m % p == 0) { m /= p; e++; }
        pp[c] = p; pe[c] = e; c++;
    }
    uint64_t P = pp[c - 1];
    unsigned char *s = (unsigned char *)calloc(P + 1, 1);
    bn S = {0}, prim = {0}, t = {0};
    bn_set_u64(&S, 0); bn_set_u64(&prim, 1);
    int j = 0;
    for (uint64_t q = 2; q <= P; q++) {
        if (s[q]) continue;
        for (uint64_t r = q * q; r <= P; r += q) s[r] = 1;
        bn_mul_u64(&prim, q);
        if (j < c && pp[j] == q) { bn_copy(&t, &prim); bn_mul_u64(&t, pe[j]); bn_add(&S, &S, &t); j++; }
    }
    /* strip gcd(S, P) */
    unsigned E = 0;
    for (int i = 0; i < c; i++) E += pe[i];
    j = 0;
    for (uint64_t q = 2; q <= P; q++) {
        if (s[q]) continue;
        while (j < c && pp[j] < q) { E -= pe[j]; j++; }   /* E = Sum_{p >= q} e_p */
        for (unsigned k = 0; k < E && bn_mod_u32(&S, (uint32_t)q) == 0; k++) bn_divmod_u32(&S, (uint32_t)q);
    }
    seq_t res = bn_to_seq(&S);
    free(s); bn_free(&S); bn_free(&prim); bn_free(&t);
    return res;
}
