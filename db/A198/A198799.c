/*
 * A198799  Smallest m such that m can be written in exactly n ways as x^2 +
 *          xy + y^2 with 0 <= x <= y.
 * https://oeis.org/A198799
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 2, a(1) = 0; otherwise the least Prod q_i^e_i (q_i = 7, 13, 19, ... the
 *            primes == 1 mod 3, e non-increasing) with Prod (e_i + 1) in {2n-1, 2n}
 * Range:     u8 n <= 2, u16 n <= 6, u32 n <= 16, u64 n <= 30, u128 n <= 70,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/bignum.h"

/* same search as before; candidates are compared by log, exactly when two
   logs are within 1e-6 */
static uint32_t P[64];
static double LP[64];
static uint32_t ex[64], bex[64];
static int bdepth;
static double blog;

static void build(bn *x, const uint32_t *e, int d)
{
    bn_set_u64(x, 1);
    for (int i = 0; i < d; i++) for (uint32_t j = 0; j + 1 < e[i]; j++) bn_mul_u32(x, P[i]);
}

static void rec(uint64_t rem, uint64_t maxf, int depth, double lg)
{
    if (rem == 1) {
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
    if (depth >= 64) return;
    for (uint64_t f = rem < maxf ? rem : maxf; f >= 2; f--) {
        if (rem % f) continue;
        double nl = lg + (double)(f - 1) * LP[depth];
        if (bdepth >= 0 && nl > blog + 1e-6) continue;
        ex[depth] = (uint32_t)f;
        rec(rem / f, f, depth + 1, nl);
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 2;
    if (n == 1) return 0;
    if (!P[0]) {
        int c = 0;
        for (uint32_t p = 7; c < 64; p += 6) {
            int pr = 1;
            for (uint32_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
            if (pr) { P[c] = p; LP[c] = log((double)p); c++; }
        }
    }
    bdepth = -1;
    rec(2 * (uint64_t)n - 1, 2 * (uint64_t)n - 1, 0, 0.0);
    rec(2 * (uint64_t)n, 2 * (uint64_t)n, 0, 0.0);
    bn x = {0};
    build(&x, bex, bdepth);
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
