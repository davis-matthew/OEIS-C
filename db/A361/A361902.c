/*
 * A361902  Least k such that n+A000045(k) is prime, or -1 if no such k
 *          exists.
 * https://oeis.org/A361902
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   least k >= 0 with n + F(k) prime; -1 for n == 14475 (mod 1647030) (Gerbicz covering set);
 *            0 iff n is prime (exact; candidates sieved by the primes below 2^14)
 * Range:     i8 n <= 152, i16 n <= 6312, i32 n <= 6312, i64 n <= 6312,
 *            i128 n <= 6312, big any n
 * Validated: full, timeout, 7123 terms through n = 7122 (2026-11-26)
 * Helpers:   bignum_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum_prime.h"

/* F(k) mod p is carried for every small prime p, so most composite
   candidates n + F(k) are rejected without forming them; the rest get a
   probable-prime test (GMP's in the big build) */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N % 1647030 == 14475) return (seq_t)-1;
    enum { LIM = 1 << 14 };
    static uint32_t pr[2000];
    static int np = 0;
    if (!np) for (uint32_t p = 2; p < LIM; p++) { int ok = 1; for (int i = 0; i < np && pr[i] * pr[i] <= p; i++) if (p % pr[i] == 0) { ok = 0; break; } if (ok) pr[np++] = p; }
    uint32_t *f0 = (uint32_t *)calloc(np, 4), *f1 = (uint32_t *)malloc(np * 4), *nm = (uint32_t *)malloc(np * 4);
    for (int i = 0; i < np; i++) { f1[i] = 1 % pr[i]; nm[i] = (uint32_t)(N % pr[i]); }
    bn F0 = {0}, F1 = {0}, t = {0};
    bn_set_u64(&F0, 0); bn_set_u64(&F1, 1);
    uint64_t k = 0;
    for (;; k++) {
        int cand = 1;
        for (int i = 0; i < np && cand; i++) {
            uint32_t r = (nm[i] + f0[i]) % pr[i];
            if (r == 0) {                                  /* p | n + F(k): prime only if equal to p */
                bn_copy(&t, &F0); bn_add_u64(&t, N);
                if (bn_cmp_u64(&t, pr[i]) != 0) cand = 0;
            }
        }
        if (cand) {
            bn_copy(&t, &F0); bn_add_u64(&t, N);
#ifdef __cplusplus
            seq_t v = bn_to_seq(&t);
            if (v >= (seq_t)2 && mpz_probab_prime_p(v.mpz().get_mpz_t(), 25)) break;
#else
            if (bn_isprime(&t)) break;
#endif
        }
        for (int i = 0; i < np; i++) { uint32_t s = (f0[i] + f1[i]) % pr[i]; f0[i] = f1[i]; f1[i] = s; }
        bn_add(&F0, &F0, &F1); bn tmp = F0; F0 = F1; F1 = tmp;
    }
    free(f0); free(f1); free(nm); bn_free(&F0); bn_free(&F1); bn_free(&t);
    return (seq_t)k;
}
