/*
 * A094291  a(n) = maximal value of C(i, j) * C(n-j, n-i) for 0 <= j <= i <=
 *          n.
 * https://oeis.org/A094291
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max over 0 <= j <= i <= n of C(i,j) C(n-j,n-i) (exact maximum)
 * Range:     u8 n <= 8, u16 n <= 14, u32 n <= 26, u64 n <= 50, u128 n <= 97,
 *            big any n
 * Validated: full, pass, 2400 terms through n = 2400 (2026-11-25)
 * Helpers:   bignum
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "../utils/bignum.h"

static void binom(bn *x, uint64_t m, uint64_t k)
{
    if (k > m) { bn_set_u64(x, 0); return; }
    if (k > m - k) k = m - k;
    bn_set_u64(x, 1);
    for (uint64_t i = 1; i <= k; i++) { bn_mul_u64(x, m - k + i); bn_divmod_u32(x, (uint32_t)i); }
}

static double lc(uint64_t m, uint64_t k) { return lgamma(m + 1.0) - lgamma(k + 1.0) - lgamma(m - k + 1.0); }

/* For fixed j, f(i) = C(i,j) C(n-j,n-i) (j <= i <= n) has
   f(i+1)/f(i) = (i+1)(n-i)/(i+1-j)^2, decreasing in i, so f is unimodal and
   its maximum sits at the first i where (i+1)(n-i) < (i+1-j)^2 (found by
   binary search, exact integers).  Among these n+1 candidates logs pick the
   largest, and all within 1e-6 (relative) of it are compared exactly. */
static uint64_t peak(uint64_t N, uint64_t j)
{
    uint64_t lo = j, hi = N;                   /* first i in [j, N] with f(i+1) < f(i), or N */
    while (lo < hi) {
        uint64_t i = lo + (hi - lo) / 2;
        unsigned __int128 l = (unsigned __int128)(i + 1) * (N - i), r = (unsigned __int128)(i + 1 - j) * (i + 1 - j);
        if (l < r) hi = i; else lo = i + 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    double best = -1;
    for (uint64_t j = 0; j <= N; j++) {
        uint64_t i = peak(N, j);
        double l = lc(i, j) + lc(N - j, N - i);
        if (l > best) best = l;
    }
    bn mx = {0}, x = {0}, y = {0};
    bn_set_u64(&mx, 0);
    for (uint64_t j = 0; j <= N; j++) {
        uint64_t i = peak(N, j);
        double l = lc(i, j) + lc(N - j, N - i);
        if (l < best - 1e-6 * (1 + fabs(best))) continue;
        binom(&x, i, j); binom(&y, N - j, N - i);
        bn_mul(&x, &x, &y);
        if (bn_cmp(&x, &mx) > 0) bn_copy(&mx, &x);
    }
    seq_t v = bn_to_seq(&mx);
    bn_free(&mx); bn_free(&x); bn_free(&y);
    return v;
}
