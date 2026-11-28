/*
 * A338758  a(n) is the sum of even-indexed terms (of every row) of first n
 *          rows of the triangle A237591.
 * https://oeis.org/A338758
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{r=1..n} Sum_{k even, 1<=k<=A003056(r)} T(r,k),
 *            T(r,k) = f(r,k) - f(r,k+1), f(r,k) = ceil((r+1)/k - (k+1)/2)
 *            (equivalently A000217(n) - A338204(n))
 * Range:     u8 n <= 40, u16 n <= 653, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int64_t A338758_f(int64_t r, int64_t k)
{
    int64_t num = 2 * (r + 1) - k * (k + 1);
    int64_t den = 2 * k;
    if (num >= 0)
        return (num + den - 1) / den;
    return num / den;
}

seq_t a(idx_t n)
{
    int64_t total = 0;
    int64_t N = (int64_t)n;
    for (int64_t r = 1; r <= N; ++r) {
        for (int64_t k = 2; k * (k + 1) / 2 <= r; k += 2) {
            total += A338758_f(r, k) - A338758_f(r, k + 1);
        }
    }
    return (seq_t)total;
}
