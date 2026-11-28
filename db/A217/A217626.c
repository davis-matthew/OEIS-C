/*
 * A217626  First differences of A215940, or first differences of permutations
 *          of (0,1,2,...,m-1) reading them as decimal numbers, divided by 9
 *          (with 10>=m, and m! > n).
 * https://oeis.org/A217626
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = (P(n+1) - P(n))/9, where P(k) is the k-th permutation of
 *            (0,...,m-1) in lexicographic order read as a decimal number,
 *            with m minimal such that m! > n
 * Range:     u8 n <= 5, u16 n <= 719, u32 n <= 40319, u64 n <= 40319,
 *            u128 n <= 40319, big any n
 * Validated: full, pass, 40319 terms through n = 40319 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    idx_t m = 1;
    idx_t fact = 1;
    while (fact <= n && m < 20) {
        ++m;
        fact *= m;
    }

    idx_t ft[21];
    ft[0] = 1;
    for (idx_t i = 1; i <= m; ++i)
        ft[i] = ft[i - 1] * i;

    idx_t rank = n - 1;
    idx_t rem[21];
    idx_t oldp[21], newp[21];
    for (idx_t i = 0; i < m; ++i)
        rem[i] = i;
    idx_t rs = m;
    for (idx_t pos = 0; pos < m; ++pos) {
        idx_t f = ft[m - 1 - pos];
        idx_t idx = rank / f;
        rank %= f;
        oldp[pos] = rem[idx];
        for (idx_t j = idx; j + 1 < rs; ++j)
            rem[j] = rem[j + 1];
        --rs;
    }
    for (idx_t i = 0; i < m; ++i)
        newp[i] = oldp[i];

    /* next permutation */
    int i = (int)m - 2;
    while (i >= 0 && newp[i] >= newp[i + 1]) --i;
    if (i < 0) return 0;
    int j = (int)m - 1;
    while (newp[j] <= newp[i]) --j;
    idx_t t = newp[i]; newp[i] = newp[j]; newp[j] = t;
    int l = i + 1, r = (int)m - 1;
    while (l < r) {
        t = newp[l]; newp[l] = newp[r]; newp[r] = t;
        ++l; --r;
    }

    seq_t pos_sum = 0, neg_sum = 0;
    for (idx_t k = 0; k < m; ++k) {
        pos_sum = pos_sum * 10 + (seq_t)newp[k];
        neg_sum = neg_sum * 10 + (seq_t)oldp[k];
    }
    seq_t diff = pos_sum - neg_sum;
    return diff / 9;
}
