/*
 * A030489  Position of n-th 2 in A030298.
 * https://oeis.org/A030489
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = S(m-1) + p*m + j, where S(m)=Sum_{k=1..m} k*k!, m is the
 *            block with Sum_{k=2..m-1} k! < n <= Sum_{k=2..m} k!, p = n -
 *            Sum_{k=2..m-1} k! - 1 (0-based), and j is the 1-based position
 *            of 2 in the p-th lexicographic permutation of 1..m (each
 *            permutation contains exactly one 2)
 * Range:     u8 n <= 53, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t cum = 0;
    idx_t f = 1;
    idx_t m;
    for (m = 2; ; ++m) {
        f *= m;
        if (cum + f >= n) break;
        cum += f;
    }
    idx_t p = n - cum - 1;

    /* S(m-1) = sum_{k=1}^{m-1} k*k! = m! - 1 */
    seq_t S = (seq_t)f - 1;

    idx_t fa[40];
    fa[0] = 1;
    for (idx_t i = 1; i < m; ++i) fa[i] = fa[i - 1] * i;

    int s[40];
    int len = (int)m;
    for (int i = 0; i < len; ++i) s[i] = i + 1;

    idx_t rem = p;
    int pos2 = 0;
    for (int i = 0; i < (int)m; ++i) {
        idx_t ff = fa[m - 1 - i];
        int q = (int)(rem / ff);
        rem %= ff;
        if (s[q] == 2) { pos2 = i + 1; break; }
        for (int k = q; k + 1 < len; ++k) s[k] = s[k + 1];
        --len;
    }

    return S + (seq_t)p * (seq_t)m + (seq_t)pos2;
}
