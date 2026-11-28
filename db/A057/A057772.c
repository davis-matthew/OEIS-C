/*
 * A057772  Inverse Euler transform of A000016.
 * https://oeis.org/A057772
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/n) * Sum_{d|n} mu(n/d)*D(d), where D(k) = k*c(k) -
 *            Sum_{i=1..k-1} D(i)*c(k-i), c(0)=1, c(k) = A000016(k) = (1/(2k)) Sum_{odd d|k}
 *            phi(d) 2^(k/d) (inverse Euler transform); exact bignums, cached across calls
 * Range:     u8 n <= 14, u16 n <= 23, u32 n <= 40, u64 n <= 73, u128 n <= 138,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/bignum.h"

static bn *A057772_c = NULL, *A057772_D = NULL;
static idx_t A057772_len = 0;

static uint64_t A057772_phi(uint64_t x)
{
    uint64_t r = x;
    for (uint64_t p = 2; p * p <= x; p++)
        if (x % p == 0) { while (x % p == 0) x /= p; r -= r / p; }
    if (x > 1) r -= r / x;
    return r;
}

static void A057772_grow(idx_t n)
{
    if (n < A057772_len) return;
    idx_t L = n + 1;
    A057772_c = (bn *)realloc(A057772_c, sizeof(bn) * (size_t)L);
    A057772_D = (bn *)realloc(A057772_D, sizeof(bn) * (size_t)L);
    bn z = {0}, s = {0}, t = {0};
    for (idx_t i = A057772_len; i < L; i++) { A057772_c[i] = z; A057772_D[i] = z; }
    for (idx_t i = A057772_len; i < L; i++) {
        if (i == 0) { bn_set_u64(&A057772_c[0], 1); continue; }
        bn_set_u64(&s, 0);
        for (idx_t d = 1; d <= i; d += 2) {
            if (i % d) continue;
            bn_set_u64(&t, A057772_phi((uint64_t)d));
            bn_shl(&t, (int)(i / d));
            bn_add(&s, &s, &t);
        }
        bn_divmod_u32(&s, (uint32_t)(2 * i));
        bn_copy(&A057772_c[i], &s);
        bn_mul_u64(&s, (uint64_t)i);                  /* D(i) = i c(i) - Sum D(j) c(i-j) >= 0 */
        for (idx_t j = 1; j < i; j++) {
            bn_mul(&t, &A057772_D[j], &A057772_c[i - j]);
            bn_sub(&s, &s, &t);
        }
        bn_copy(&A057772_D[i], &s);
    }
    bn_free(&s); bn_free(&t);
    A057772_len = L;
}

static int A057772_mu(idx_t x)
{
    int r = 1;
    for (idx_t p = 2; p * p <= x; p++)
        if (x % p == 0) { x /= p; if (x % p == 0) return 0; r = -r; }
    if (x > 1) r = -r;
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    A057772_grow(n);
    bn pos = {0}, neg = {0};
    for (idx_t j = 1; j <= n; j++) {
        if (n % j) continue;
        int mu = A057772_mu(n / j);
        if (mu > 0) bn_add(&pos, &pos, &A057772_D[j]);
        else if (mu < 0) bn_add(&neg, &neg, &A057772_D[j]);
    }
    bn_sub(&pos, &pos, &neg);
    bn_divmod_u32(&pos, (uint32_t)n);
    seq_t res = bn_to_seq(&pos);
    bn_free(&pos); bn_free(&neg);
    return res;
}
