/*
 * A055079  Smallest number with exactly n nonprime divisors.
 * https://oeis.org/A055079
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, nice
 * Formula:   a(n) = least m with tau(m) - omega(m) = n: m = Prod prime(i)^(f_i - 1) over
 *            factorisations n + k = f_1 ... f_k (f_1 >= ... >= f_k >= 2), any k; a(1) = 1
 * Range:     u8 n <= 10, u16 n <= 34, u32 n <= 34, u64 n <= 70, u128 n <= 190,
 *            big any n
 * Validated: full, pass, 4438 terms through n = 4438 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/bignum.h"

/* m with k distinct primes has tau(m) - k nonprime divisors, so tau(m) = n + k
   with exactly k factors; the least such m puts non-increasing exponents on
   2, 3, 5, ...  Candidates are compared by log, exactly when within 1e-6. */
static uint32_t P[64];
static double LP[64];
static uint32_t ex[64], bex[64];
static int bdepth;
static double blog;

static void build(bn *x, const uint32_t *e, int d)
{
    bn_set_u64(x, 1);
    for (int i = 0; i < d; i++)
        for (uint32_t j = 0; j + 1 < e[i]; j++) bn_mul_u32(x, P[i]);
}

static void rec(uint64_t rem, uint64_t maxf, int depth, int want, double lg)
{
    if (rem == 1) {
        if (depth != want) return;
        int better;
        if (bdepth < 0 || lg < blog - 1e-6) better = 1;
        else if (lg > blog + 1e-6) better = 0;
        else {
            bn x = {0}, y = {0};
            build(&x, ex, depth); build(&y, bex, bdepth);
            better = bn_cmp(&x, &y) < 0;
            bn_free(&x); bn_free(&y);
        }
        if (better) { blog = lg; bdepth = depth; for (int i = 0; i < depth; i++) bex[i] = ex[i]; }
        return;
    }
    if (depth >= want) return;
    for (uint64_t f = rem < maxf ? rem : maxf; f >= 2; f--) {
        if (rem % f) continue;
        double nl = lg + (double)(f - 1) * LP[depth];
        if (bdepth >= 0 && nl > blog + 1e-6) continue;
        ex[depth] = (uint32_t)f;
        rec(rem / f, f, depth + 1, want, nl);
    }
}

seq_t a(idx_t n)
{
    if (!P[0]) {
        int c = 0;
        for (uint32_t p = 2; c < 64; p++) {
            int pr = 1;
            for (uint32_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
            if (pr) { P[c] = p; LP[c] = log((double)p); c++; }
        }
    }
    uint64_t N = (uint64_t)n;
    if (N == 1) return 1;
    bdepth = -1;
    for (int k = 1; k < 64 && ((uint64_t)1 << k) <= N + (uint64_t)k; k++)  /* k factors >= 2 */
        rec(N + (uint64_t)k, N + (uint64_t)k, 0, k, 0.0);
    bn x = {0};
    build(&x, bex, bdepth);
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
