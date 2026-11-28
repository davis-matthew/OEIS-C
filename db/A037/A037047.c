/*
 * A037047  Starting at n, "say what you see"; sequence gives number of primes
 *          obtained before first composite number appears.
 * https://oeis.org/A037047
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   number of primes in the look-and-say chain from n before the first composite
 * Range:     u8 n <= 20000, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-25)
 * Helpers:   bignum_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum_prime.h"

/* the chain is kept as digit strings; each term is tested exactly as a
   multi-limb value (bignum_prime: deterministic below 2^64) */
seq_t a(idx_t n)
{
    size_t len = 0, cap = 32;
    unsigned char *s = (unsigned char *)malloc(cap), *t;
    char buf[24];
    int k = 0;
    for (uint64_t v = (uint64_t)n; v; v /= 10) buf[k++] = (char)(v % 10);
    for (int i = k - 1; i >= 0; i--) s[len++] = (unsigned char)buf[i];   /* most significant first */
    uint64_t cnt = 0;
    bn x = {0};
    for (;;) {
        size_t tl = 0, tc = 2 * len + 2;
        t = (unsigned char *)malloc(tc);
        for (size_t i = 0; i < len;) {
            size_t j = i;
            while (j < len && s[j] == s[i]) j++;
            size_t run = j - i;
            char rb[24]; int rk = 0;
            for (size_t v = run; v; v /= 10) rb[rk++] = (char)(v % 10);
            if (tl + rk + 1 > tc) { tc = 2 * (tl + rk + 1); t = (unsigned char *)realloc(t, tc); }
            for (int q = rk - 1; q >= 0; q--) t[tl++] = (unsigned char)rb[q];
            t[tl++] = s[i];
            i = j;
        }
        free(s); s = t; len = tl;
        bn_set_u64(&x, 0);
        for (size_t i = 0; i < len; i++) { bn_mul_u32(&x, 10); bn_add_u64(&x, s[i]); }
        if (!bn_isprime(&x)) break;
        cnt++;
    }
    free(s); bn_free(&x);
    return (seq_t)cnt;
}
