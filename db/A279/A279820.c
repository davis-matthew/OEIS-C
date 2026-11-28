/*
 * A279820  Irregular triangle read by rows in which T(n,k) is the number of
 *          cells in the k-th horizontal bar of the n-th row of a diagram
 *          which is similar to the diagram of A237591, but here the
 *          even-indexed zig-zag paths are in the right hand part of the
 *          structure.
 * https://oeis.org/A279820
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = T(r,k) flattened; with C_j(r) = (r >= j(j+1)/2 ? floor((r
 *            - j(j+1)/2)/j) + 1 : 0) (cumulative count of partitions of m <=
 *            r into j consecutive parts), row r has K=A003056(r) bars b_j =
 *            C_j(r) - C_{j+2}(r), listed for odd j ascending, then even j
 *            descending
 * Range:     u8 n <= 106, u16 n <= 106, u32 n <= 106, u64 n <= 106,
 *            u128 n <= 106, big any n
 * Validated: partial, pass, 106 terms through n = 106 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A279820_K(uint64_t r)
{
    uint64_t k = (uint64_t)((sqrt(8.0 * (double)r + 1.0) - 1.0) / 2.0);
    while ((k + 1) * (k + 2) / 2 <= r) k++;
    while (k > 0 && k * (k + 1) / 2 > r) k--;
    return k;
}

static uint64_t A279820_C(uint64_t r, uint64_t j)
{
    uint64_t t = j * (j + 1) / 2;
    if (r < t) return 0;
    return (r - t) / j + 1;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t r = 0, cum = 0, len = 0;
    while (cum < n) {
        ++r;
        len = A279820_K(r);
        cum += len;
    }
    uint64_t p = n - (cum - len);   /* 1-based position in row */
    uint64_t K = len;
    uint64_t o = (K + 1) / 2;
    uint64_t e = K / 2;
    uint64_t j;
    if (p <= o) {
        j = 2 * p - 1;
    } else {
        uint64_t q = p - o;
        j = 2 * (e - q + 1);
    }
    uint64_t v = A279820_C(r, j) - A279820_C(r, j + 2);
    return (seq_t)v;
}
