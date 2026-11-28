/*
 * A338784  a(n) is the smallest number with exactly n divisors such that all
 *          its divisors end with the same digit (which is necessarily 1).
 * https://oeis.org/A338784
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   least m with exactly n divisors all ending in 1: m = Prod q_i^(f_i - 1), q_i the primes ending
 *            in 1 (11, 31, 41, ...), f_1 >= f_2 >= ... a factorisation of n
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 22, u128 n <= 40,
 *            big any n
 * Validated: full, pass, 966 terms through n = 966 (2026-11-26)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/bignum.h"

/* every divisor ends in 1 iff every prime factor does; the least such m with
   tau(m) = n puts non-increasing exponents on 11, 31, 41, ...  Candidates are
   compared by log, exactly when within 1e-6 */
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
    if (!P[0]) {
        int c = 0;
        for (uint32_t p = 11; c < 64; p += 10) {
            int pr = 1;
            for (uint32_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
            if (pr) { P[c] = p; LP[c] = log((double)p); c++; }
        }
    }
    if (n == 1) return 1;
    bdepth = -1;
    rec((uint64_t)n, (uint64_t)n, 0, 0.0);
    bn x = {0};
    build(&x, bex, bdepth);
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
