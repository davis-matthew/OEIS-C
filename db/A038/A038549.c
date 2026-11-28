/*
 * A038549  Least number with exactly n divisors that are at most its square
 *          root.
 * https://oeis.org/A038549
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min(L(2n-1), L(2n)), L(d) = least number with exactly d divisors
 * Range:     u8 n <= 10, u16 n <= 18, u32 n <= 36, u64 n <= 78, u128 n <= 138,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/bignum.h"

/* L(d): exponents e_i = f_i - 1 for a factorisation d = f_1 f_2 ... with
   f_1 >= f_2 >= ... >= 2, placed on 2, 3, 5, ...  Candidates are compared by
   log, with an exact multi-limb comparison when two logs are within 1e-6. */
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

static void consider(int depth, double lg)
{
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
}

static void rec(uint64_t rem, uint64_t maxf, int depth, double lg)
{
    if (rem == 1) { consider(depth, lg); return; }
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
    if (!P[0]) {
        int c = 0;
        for (uint32_t p = 2; c < 64; p++) {
            int pr = 1;
            for (uint32_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
            if (pr) { P[c] = p; LP[c] = log((double)p); c++; }
        }
    }
    uint64_t N = (uint64_t)n;
    bdepth = -1;
    if (2 * N - 1 == 1) consider(0, 0.0); else rec(2 * N - 1, 2 * N - 1, 0, 0.0);
    rec(2 * N, 2 * N, 0, 0.0);                     /* same running minimum */
    bn x = {0};
    build(&x, bex, bdepth);
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
