/*
 * A046112  a(n) is smallest integral radius of circle centered at (0,0)
 *          having 8n-4 lattice points on its circumference; a(n)/2 is
 *          smallest half-integral radius circle centered at (1/2,0) having
 *          4n-2 lattice points; a(n)/3 is smallest third-integral radius
 *          circle centered at (1/3,0) having 2n-1 lattice points.
 * https://oeis.org/A046112
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min Prod q_i^((f_i - 1)/2) over factorisations 2n-1 = f_1 f_2 ... with
 *            odd f_1 >= f_2 >= ... >= 3, q_i the primes == 1 (mod 4) in increasing order
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 14, u64 n <= 29, u128 n <= 56,
 *            big any n
 * Validated: full, pass, 1439 terms through n = 1439 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/bignum.h"

/* A circle of radius R about the origin has 4 Prod (2 e_i + 1) lattice points,
   e_i the exponents of the primes == 1 (mod 4) in R; so 8n - 4 points need
   Prod (2 e_i + 1) = 2n - 1, and the least R uses 5, 13, 17, ... with
   non-increasing exponents.  Candidates are compared by log, exactly when two
   logs are within 1e-6. */
static uint32_t P[64];
static double LP[64];
static uint32_t ex[64], bex[64];
static int bdepth;
static double blog;

static void build(bn *x, const uint32_t *e, int d)
{
    bn_set_u64(x, 1);
    for (int i = 0; i < d; i++)
        for (uint32_t j = 0; j < (e[i] - 1) / 2; j++) bn_mul_u32(x, P[i]);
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
    for (uint64_t f = rem < maxf ? rem : maxf; f >= 3; f--) {
        if (rem % f) continue;                     /* rem is odd, so f is odd */
        double nl = lg + (double)((f - 1) / 2) * LP[depth];
        if (bdepth >= 0 && nl > blog + 1e-6) continue;
        ex[depth] = (uint32_t)f;
        rec(rem / f, f, depth + 1, nl);
    }
}

seq_t a(idx_t n)
{
    if (!P[0]) {
        int c = 0;
        for (uint32_t p = 5; c < 64; p += 4) {
            int pr = 1;
            for (uint32_t q = 2; q * q <= p; q++) if (p % q == 0) { pr = 0; break; }
            if (pr) { P[c] = p; LP[c] = log((double)p); c++; }
        }
    }
    bdepth = -1;
    rec(2 * (uint64_t)n - 1, 2 * (uint64_t)n - 1, 0, 0.0);
    bn x = {0};
    build(&x, bex, bdepth);
    seq_t v = bn_to_seq(&x);
    bn_free(&x);
    return v;
}
