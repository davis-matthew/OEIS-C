/*
 * A342017  a(n) = A342007(A327860(n)), where A342007 is multiplicative with
 *          a(p^e) = p^floor(e/p), and A327860 is arithmetic derivative of
 *          A276086.
 * https://oeis.org/A342017
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   D = A003415(A276086(n)) (arithmetic derivative); a(n) = Prod q^floor(v_q(D)/q) over primes q
 *            (only q with q^q <= D can contribute; exact)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static uint64_t nth_prime_small(uint64_t i)      /* prime(i), i >= 1 */
{
    uint64_t c = 0, p = 1;
    while (c < i) { p++; int pr = 1; for (uint64_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; } c += pr; }
    return p;
}

seq_t a(idx_t n)
{
    uint64_t t = (uint64_t)n, P[64], Dg[64];
    int c = 0;
    for (uint64_t i = 1; t; i++) { P[c] = nth_prime_small(i); Dg[c] = t % P[c]; t /= P[c]; c++; }
    bn m = {0}, D = {0}, u = {0};
    bn_set_u64(&m, 1);
    for (int i = 0; i < c; i++) for (uint64_t e = 0; e < Dg[i]; e++) bn_mul_u64(&m, P[i]);
    bn_set_u64(&D, 0);
    for (int i = 0; i < c; i++) {
        if (!Dg[i]) continue;
        bn_copy(&u, &m); bn_divmod_u32(&u, (uint32_t)P[i]); bn_mul_u64(&u, Dg[i]);
        bn_add(&D, &D, &u);
    }
    seq_t r = 1;
    if (!bn_is_zero(&D)) {
        int bits = bn_bits(&D);
        for (uint64_t q = 2;; q++) {
            int pr = 1;
            for (uint64_t s = 2; s * s <= q; s++) if (q % s == 0) { pr = 0; break; }
            if (!pr) continue;
            uint64_t lg = 0;
            for (uint64_t x = q; x > 1; x >>= 1) lg++;              /* floor(log2 q) */
            if ((q * lg) > (uint64_t)bits + 1) break;              /* q^q > D: no exponent >= q */
            bn_copy(&u, &D);
            uint64_t e = 0;
            while (bn_mod_u32(&u, (uint32_t)q) == 0) { bn_divmod_u32(&u, (uint32_t)q); e++; }
            for (uint64_t k = 0; k < e / q; k++) r *= (seq_t)q;
        }
    }
    bn_free(&m); bn_free(&D); bn_free(&u);
    return r;
}
