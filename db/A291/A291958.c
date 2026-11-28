/*
 * A291958  Row sums of A291957.
 * https://oeis.org/A291958
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..A003056(n)} A291957(n,k), where T(m,k) =
 *            T(m-k,k-1) - T(m-k,k) + T(m-k,k+1), T(0,0) = 1, T(m,0) = 0 for m
 *            > 0
 * Range:     i8 n <= 79, i16 n <= 257, i32 n <= 814, i64 n <= 2801,
 *            i128 n <= 10000, big n <= 7593
 * Validated: full, timeout, 7594 terms through n = 7593 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static unsigned long long A291958_rowmax(unsigned long long r)
{
    unsigned long long lo = 0, hi = 1ULL << 32;
    while (hi - lo > 1) {
        unsigned long long mid = lo + (hi - lo) / 2;
        if (mid * (mid + 1) / 2 <= r) lo = mid; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    unsigned long long r = (unsigned long long)n;
    unsigned long long W = A291958_rowmax(r) + 3;
    seq_t *T = mem_new(seq_t, (size_t)((r + 1) * W));
    T[0] = 1;
    unsigned long long s = 0;
    for (unsigned long long m = 1; m <= r; m++) {
        while ((s + 1) * (s + 2) / 2 <= m) s++;
        for (unsigned long long k = 1; k <= s; k++) {
            seq_t *p = T + (size_t)((m - k) * W);
            seq_t v = p[k - 1] - p[k] + p[k + 1];
            T[(size_t)(m * W + k)] = v;
        }
    }
    seq_t sum = 0;
    unsigned long long smax = A291958_rowmax(r);
    for (unsigned long long k = 0; k <= smax; k++)
        sum += T[(size_t)(r * W + k)];
    mem_free(T);
    return sum;
}
