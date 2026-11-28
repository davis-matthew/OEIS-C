/*
 * A328579  a(n) = A053669(A276086(A276086(n))).
 * https://oeis.org/A328579
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A053669(A276086(A276086(n))) = prime(i) for the least i whose primorial base digit
 *            of A276086(n) is 0 (exact)
 * Range:     u8 n <= 32768, u16 n <= 32768, u32 n <= 32768, u64 n <= 32768,
 *            u128 n <= 32768, big any n
 * Validated: full, pass, 32769 terms through n = 32768 (2026-11-26)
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

/* x = A276086(n) = Prod prime(i+1)^(d_i), d_i the primorial base digits of n (exact) */
static void a276086(bn *x, uint64_t n)
{
    bn_set_u64(x, 1);
    for (uint64_t i = 1; n; i++) {
        uint64_t p = nth_prime_small(i), d = n % p;
        n /= p;
        for (uint64_t e = 0; e < d; e++) bn_mul_u64(x, nth_prime_small(i));
    }
}

/* primorial base digits of a multi-limb x (least significant first); returns count */
static int primorial_digits(const bn *x, uint32_t *dig, int maxd)
{
    bn t = {0};
    bn_copy(&t, x);
    int c = 0;
    for (uint64_t i = 1; !bn_is_zero(&t) && c < maxd; i++) dig[c++] = bn_divmod_u32(&t, (uint32_t)nth_prime_small(i));
    bn_free(&t);
    return c;
}

seq_t a(idx_t n)
{
    bn x = {0};
    a276086(&x, (uint64_t)n);
    uint32_t *dig = (uint32_t *)malloc(sizeof(uint32_t) * (size_t)(32 * x.n + 64));
    int c = primorial_digits(&x, dig, 32 * x.n + 64), i = 0;
    while (i < c && dig[i] != 0) i++;                     /* digit i (prime(i+1)) is 0, or past the top */
    free(dig); bn_free(&x);
    return (seq_t)nth_prime_small((uint64_t)i + 1);
}
