/*
 * A356666  Smallest m such that the m-th Lucas number has exactly n divisors
 *          that are also Lucas numbers.
 * https://oeis.org/A356666
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(2) = 0; else the least of o (3 | o, tau(o) = n-1), o (3 not | o, tau(o) = n), 2o (3 | o, tau(o) = n-2),
 *            2o (3 not | o, tau(o) = n-1), o odd and least for its case (same case split as before; exact)
 * Range:     u8 n <= 10, u16 n <= 26, u32 n <= 58, u64 n <= 123,
 *            u128 n <= 317, big any n
 * Validated: full, pass, 382 terms through n = 382 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/bignum.h"

/* least odd o with tau(o) = t, using the primes 3, 5, 7, ... (with3, 3 | o)
   or 5, 7, 11, ... (3 not dividing o); non-increasing exponents; logs with an
   exact comparison when within 1e-6.  Returns 0 if none. */
static uint32_t P[2][64];
static double LP[2][64];
static uint32_t ex[64], bex[64];
static int bdepth, W;
static double blog;

static void build(bn *x, const uint32_t *e, int d)
{
    bn_set_u64(x, 1);
    for (int i = 0; i < d; i++) for (uint32_t j = 0; j + 1 < e[i]; j++) bn_mul_u32(x, P[W][i]);
}

static void rec(uint64_t rem, uint64_t maxf, int depth, double lg)
{
    if (rem == 1) {
        int better;
        if (bdepth < 0 || lg < blog - 1e-6) better = 1;
        else if (lg > blog + 1e-6) better = 0;
        else { bn x = {0}, y = {0}; build(&x, ex, depth); build(&y, bex, bdepth); better = bn_cmp(&x, &y) < 0; bn_free(&x); bn_free(&y); }
        if (better) { blog = lg; bdepth = depth; for (int i = 0; i < depth; i++) bex[i] = ex[i]; }
        return;
    }
    if (depth >= 64) return;
    for (uint64_t f = rem < maxf ? rem : maxf; f >= 2; f--) {
        if (rem % f) continue;
        double nl = lg + (double)(f - 1) * LP[W][depth];
        if (bdepth >= 0 && nl > blog + 1e-6) continue;
        ex[depth] = (uint32_t)f;
        rec(rem / f, f, depth + 1, nl);
    }
}

static int least_odd(bn *out, uint64_t t, int with3)
{
    if (t == 0) return 0;
    if (t == 1) { if (with3) return 0; bn_set_u64(out, 1); return 1; }
    W = with3 ? 0 : 1;
    bdepth = -1;
    rec(t, t, 0, 0.0);
    build(out, bex, bdepth);
    return 1;
}

seq_t a(idx_t n)
{
    if (!P[0][0])
        for (int w = 0; w < 2; w++) {
            int c = 0;
            for (uint32_t p = w ? 5 : 3; c < 64; p += 2) {
                int pr = 1;
                for (uint32_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
                if (pr) { P[w][c] = p; LP[w][c] = log((double)p); c++; }
            }
        }
    uint64_t N = (uint64_t)n;
    if (N == 2) return 0;                          /* L(0) = 2: divisors 1 = L(1), 2 = L(0) */
    bn best = {0}, o = {0};
    int have = 0;
    struct { int64_t t; int w; int dbl; } cs[4] = {{(int64_t)N - 1, 1, 0}, {(int64_t)N, 0, 0}, {(int64_t)N - 2, 1, 1}, {(int64_t)N - 1, 0, 1}};
    for (int i = 0; i < 4; i++) {
        if (cs[i].t < 1) continue;
        if (!least_odd(&o, (uint64_t)cs[i].t, cs[i].w)) continue;
        if (cs[i].dbl) bn_shl(&o, 1);
        if (!have || bn_cmp(&o, &best) < 0) { bn_copy(&best, &o); have = 1; }
    }
    seq_t v = bn_to_seq(&best);
    bn_free(&best); bn_free(&o);
    return v;
}
