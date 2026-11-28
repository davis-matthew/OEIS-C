/*
 * A054076  Permutation of N: a(n)+C(k,2), where a=A054073 and
 *          k=Floor((1+sqrt(8n-3))/2).
 * https://oeis.org/A054076
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A054073(n) + C(k,2), k = floor((1+sqrt(8n-3))/2) i.e.
 *            T(k-1) < n <= T(k); A054073(n) = position-th element of the
 *            permutation of 1..k ordering {h*sqrt(2)}, compared exactly in
 *            integers
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

static uint64_t A054076_isqrt2sq(uint64_t h)
{
    /* floor(h*sqrt(2)) = floor(sqrt(2*h*h)) */
    unsigned __int128 v = (unsigned __int128)2 * h * h;
    uint64_t r = (uint64_t)sqrtl((long double)v);
    while ((unsigned __int128)r * r > v) --r;
    while ((unsigned __int128)(r + 1) * (r + 1) <= v) ++r;
    return r;
}

static bool A054076_less(uint64_t h, uint64_t g, uint64_t fh, uint64_t fg)
{
    /* frac(h*sqrt2) < frac(g*sqrt2)  <=>  d*sqrt2 < e */
    __int128 d = (__int128)h - (__int128)g;
    __int128 e = (__int128)fh - (__int128)fg;
    if (d >= 0) {
        if (e <= 0) return false;
        return 2 * d * d < e * e;
    } else {
        if (e >= 0) return true;
        return 2 * d * d > e * e;
    }
}

static uint64_t *A054076_fl;

static int A054076_cmp(const void *a, const void *b)
{
    uint64_t h = *(const uint64_t *)a, g = *(const uint64_t *)b;
    if (h == g) return 0;
    return A054076_less(h, g, A054076_fl[h - 1], A054076_fl[g - 1]) ? -1 : 1;
}

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)((sqrtl(8.0L * (long double)n + 1.0L) - 1.0L) / 2.0L);
    if (k < 1) k = 1;
    while ((unsigned __int128)k * (k + 1) / 2 < n) ++k;
    while (k > 1 && (unsigned __int128)(k - 1) * k / 2 >= n) --k;
    uint64_t prev = (uint64_t)((unsigned __int128)(k - 1) * k / 2);
    uint64_t pos = n - prev - 1;

    seq_t add = (seq_t)k * ((seq_t)k - 1) / 2;
    if (k == 1) return (seq_t)1 + add;

    uint64_t *items = (uint64_t *)malloc(k * sizeof(uint64_t));
    uint64_t *fl = (uint64_t *)malloc(k * sizeof(uint64_t));
    if (!items || !fl) { free(items); free(fl); return 0; }
    for (uint64_t i = 0; i < k; ++i) {
        items[i] = i + 1;
        fl[i] = A054076_isqrt2sq(i + 1);
    }
    A054076_fl = fl;
    qsort(items, (size_t)k, sizeof(uint64_t), A054076_cmp);
    uint64_t v = items[pos];
    free(items);
    free(fl);
    return (seq_t)v + add;
}
