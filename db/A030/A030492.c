/*
 * A030492  Position of n-th 5 in A030298.
 * https://oeis.org/A030492
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m! + p*m + j, where perm p (0-based) of 1..m is the n-th
 *            permutation among all those with m>=5 in A030298 order, and j is
 *            the 0-based index of 5 in it (every permutation of size m>=5
 *            contains exactly one 5)
 * Range:     u8 n <= 27, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t rem = n - 1;
    int m = 5;
    for (;; ++m) {
        if (m >= 21) break;               /* m! exceeds any 64-bit rem */
        idx_t f = 1;
        for (int i = 2; i <= m; ++i) f *= (idx_t)i;
        if (rem < f) break;
        rem -= f;
    }
    idx_t p = rem;

    idx_t facts[22];
    facts[0] = 1;
    for (int i = 1; i <= 20; ++i) facts[i] = facts[i - 1] * (idx_t)i;

    int avail[32];
    int len = m;
    for (int i = 0; i < m; ++i) avail[i] = i + 1;

    int idx5 = 0;
    for (int i = 0; i < m; ++i) {
        idx_t f = facts[m - 1 - i];
        idx_t pos = p / f;
        p %= f;
        int v = avail[(int)pos];
        if (v == 5) idx5 = i;
        for (int k = (int)pos; k + 1 < len; ++k) avail[k] = avail[k + 1];
        --len;
    }

    seq_t fm = 1;
    for (int i = 2; i <= m; ++i) fm *= (seq_t)i;

    return fm + (seq_t)rem * (seq_t)m + (seq_t)idx5;
}
