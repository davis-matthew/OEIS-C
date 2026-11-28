/*
 * A030491  Position of n-th 4 in A030298.
 * https://oeis.org/A030491
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m! + j*m + p, where m>=4 is the block size with
 *            sum_{k=4}^{m-1} k! < n <= sum_{k=4}^{m} k!, j = n - 1 -
 *            sum_{k=4}^{m-1} k! is the 0-based lexicographic index of the
 *            permutation of 1..m holding the n-th 4, and p is the 0-based
 *            position of 4 in it (each permutation of 1..m, m>=4, has
 *            exactly...
 * Range:     u8 n <= 50, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t fact = 6;      /* 3! */
    seq_t prev = 0;      /* number of 4s in blocks 4..m-1 */
    int m = 3;
    for (;;) {
        ++m;
        fact = fact * (seq_t)m;
        if (N <= prev + fact) break;
        prev += fact;
    }
    seq_t j = N - prev - 1;

    int avail[40];
    int len = m;
    for (int i = 0; i < m; ++i) avail[i] = i + 1;

    int p = 0;
    for (int i = 0; i < m; ++i) {
        seq_t f = 1;
        for (int k = 2; k <= m - 1 - i; ++k) f = f * (seq_t)k;
        int pos = (int)(j / f);
        j = j % f;
        if (avail[pos] == 4) p = i;
        for (int k = pos; k + 1 < len; ++k) avail[k] = avail[k + 1];
        --len;
    }

    /* recompute j (index of permutation) since it was consumed */
    seq_t jj = N - prev - 1;
    return fact + jj * (seq_t)m + (seq_t)p;
}
