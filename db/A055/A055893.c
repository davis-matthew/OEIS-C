/*
 * A055893  Inverse Moebius transform of partition triangle A008284.
 * https://oeis.org/A055893
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = Sum_{d | gcd(r,k)} T(r/d, k/d), where n is the k-th entry
 *            of row r of the triangle and T(m,j) = A008284(m,j) = number of
 *            partitions of m into j parts; T(m,j) = T(m-1,j-1) + T(m-j,j),
 *            T(0,0) = 1
 * Range:     u8 n <= 95, u16 n <= 95, u32 n <= 95, u64 n <= 95, u128 n <= 95,
 *            big any n
 * Validated: partial, pass, 95 terms through n = 95 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A055893_tab = NULL;
static size_t A055893_R = 0;   /* table covers rows 0..R */

static void A055893_build(size_t R)
{
    size_t W = R + 1;
    if (A055893_tab) mem_free(A055893_tab);
    A055893_tab = mem_new(seq_t, W * W);
    A055893_R = R;
    A055893_tab[0] = 1;
    for (size_t m = 1; m <= R; ++m) {
        for (size_t j = 1; j <= m; ++j) {
            seq_t v = A055893_tab[(m - 1) * W + (j - 1)];
            if (m >= j) v += A055893_tab[(m - j) * W + j];
            A055893_tab[m * W + j] = v;
        }
    }
}

seq_t a(idx_t n)
{
    idx_t lo = 1, hi = 4294967295ULL;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (mid * (mid + 1) / 2 >= n) hi = mid; else lo = mid + 1;
    }
    idx_t r = lo;
    idx_t k = n - r * (r - 1) / 2;
    if (A055893_tab == NULL || A055893_R < (size_t)r) {
        size_t R = (size_t)r;
        if (R < 64) R = 64;
        A055893_build(R);
    }
    size_t W = A055893_R + 1;
    idx_t x = r, y = k;
    while (y) { idx_t t = x % y; x = y; y = t; }
    idx_t g = x;
    seq_t s = 0;
    for (idx_t d = 1; d <= g; ++d) {
        if (g % d) continue;
        s += A055893_tab[(size_t)(r / d) * W + (size_t)(k / d)];
    }
    return s;
}
