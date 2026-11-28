/*
 * A329921  Integral solutions to Mordell's equation y^2 = x^3 - n with
 *          minimal absolute value of x (a(n) gives x-values).
 * https://oeis.org/A329921
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   the integer point (x,y) on y^2 = x^3 + n with |x| least (positive
 *            x on a tie), (0,0) if none; a(n) = its x. All points with |x|
 *            <= 3e7 are tabulated in one pass over x
 * Range:     i8 n <= 518, i16 n <= 7173, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

/* Integer points on y^2 = x^3 + n (the entry's examples: 12 -> (-2,2), 18 ->
   (7,19)) with |x| least, the positive x on a tie (260 -> (4,18), not
   (-4,14)); (0,0) when there is none. One pass over x fills a table for all
   n <= N: n = y^2 - x^3 in [1, N] needs y just above sqrt(x^3) (for x < 0,
   |x| <= N^(1/3)), so each x gives few n. x runs to 3e7, past the largest
   solution for |n| <= 10^4 (minimal |x| reaches 309843, at n = 7174). The old
   code stopped at |x| = 1000 and took the negative x on a tie. */
#define A329921_XMAX 30000000LL

static int64_t *A329921_bx = NULL;   /* x of the least-|x| point, per n */
static int64_t *A329921_by = NULL;
static unsigned char *A329921_has = NULL;
static uint64_t A329921_N = 0;

static uint64_t A329921_isqrt(unsigned __int128 v)
{
    uint64_t s = (uint64_t)sqrtl((long double)v);
    while ((unsigned __int128)s * s > v) s--;
    while ((unsigned __int128)(s + 1) * (s + 1) <= v) s++;
    return s;
}

static void A329921_take(uint64_t n, int64_t x, int64_t y)
{
    int64_t ax = x < 0 ? -x : x;
    if (A329921_has[n]) {
        int64_t bx = A329921_bx[n], abx = bx < 0 ? -bx : bx;
        if (ax > abx || (ax == abx && x <= bx)) return;
    }
    A329921_has[n] = 1; A329921_bx[n] = x; A329921_by[n] = y;
}

static void A329921_build(uint64_t N)
{
    int64_t x;
    free(A329921_bx); free(A329921_by); free(A329921_has);
    A329921_bx = (int64_t *)calloc(N + 1, sizeof(int64_t));
    A329921_by = (int64_t *)calloc(N + 1, sizeof(int64_t));
    A329921_has = (unsigned char *)calloc(N + 1, 1);
    if (!A329921_bx || !A329921_by || !A329921_has) exit(EXIT_FAILURE);
    for (x = -(int64_t)cbrt((double)N) - 2; x <= A329921_XMAX; x++) {
        __int128 x3 = (__int128)x * x * x;
        unsigned __int128 lo = x3 + 1 > 0 ? (unsigned __int128)(x3 + 1) : 0;
        uint64_t y = A329921_isqrt(lo);
        if ((unsigned __int128)y * y < lo) y++;
        for (;; y++) {
            __int128 n = (__int128)y * y - x3;
            if (n > (__int128)N) break;
            if (n >= 1) A329921_take((uint64_t)n, x, (int64_t)y);
        }
    }
    A329921_N = N;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m < 1) return (seq_t)0;
    if (m > A329921_N) {
        uint64_t N = A329921_N ? A329921_N : 10000;
        while (N < m) N *= 2;
        A329921_build(N);
    }
    if (!A329921_has[m]) return (seq_t)0;
    return (seq_t)A329921_bx[m];
}
