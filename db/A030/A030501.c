/*
 * A030501  Position of n-th 5 in A030496.
 * https://oeis.org/A030501
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m! - 1 + r*m + p, where m>=5 and r (0<=r<m!) locate the
 *            n-th perm of 1..m, in antilexicographic order, among blocks of
 *            size m!, and p is the 1-based position of the value 5 in that
 *            permutation. Each permutation of 1..m with m>=5 contains exactly
 *            one 5
 * Range:     u8 n <= 27, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t rem = n - 1;
    idx_t m = 5;
    idx_t fm = 120;
    while (rem >= fm) {
        rem -= fm;
        m++;
        fm *= m;
    }
    idx_t r = rem;
    idx_t rank = fm - 1 - r;   /* lexicographic rank */

    idx_t fact[24];
    fact[0] = 1;
    for (idx_t i = 1; i < m; ++i) fact[i] = fact[i - 1] * i;

    idx_t digits[24];
    for (idx_t i = 0; i < m; ++i) digits[i] = i + 1;

    idx_t pos = 0;
    idx_t rr = rank;
    for (idx_t i = 0; i < m; ++i) {
        idx_t bs = fact[m - 1 - i];
        idx_t idx = rr / bs;
        rr %= bs;
        idx_t val = digits[idx];
        if (val == 5) { pos = i; break; }
        for (idx_t j = idx; j + 1 < m - i; ++j) digits[j] = digits[j + 1];
    }

    return (seq_t)(fm - 1) + (seq_t)r * (seq_t)m + (seq_t)(pos + 1);
}
