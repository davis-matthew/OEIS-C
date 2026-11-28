/*
 * A164561  Triangle with elements A120070(m,n)/A120072(m,n) read by rows,
 *          m>=2, 1<=n<m.
 * https://oeis.org/A164561
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   a(m,n) = (m^2-n^2)/numerator((m^2-n^2)/(m^2*n^2)) = gcd(m^2-n^2,
 *            m^2*n^2), read by rows m>=2, 1<=n<m; a(2) is m=2, n=1
 * Range:     u8 n <= 96, u16 n <= 96, u32 n <= 96, u64 n <= 96, u128 n <= 96,
 *            big any n
 * Validated: partial, pass, 95 terms through n = 96 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    idx_t p = n - 2;          /* zero-based position in the flattened triangle */
    idx_t m = 2;
    while (p >= m - 1) {      /* row m has m-1 entries */
        p -= m - 1;
        ++m;
    }
    idx_t k = p + 1;          /* column, 1 <= k < m */

    seq_t m_sq = (seq_t)m * (seq_t)m;
    seq_t k_sq = (seq_t)k * (seq_t)k;
    seq_t diff = m_sq - k_sq;

    /* gcd(diff, m^2 * k^2) = g1 * gcd(diff/g1, k^2) with g1 = gcd(diff, m^2) */
    seq_t g1 = gcd(diff, m_sq);
    seq_t g2 = gcd(diff / g1, k_sq);
    return g1 * g2;
}
